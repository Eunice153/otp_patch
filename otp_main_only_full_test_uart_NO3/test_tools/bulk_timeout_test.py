"""Verify large-frame reception and timeout recovery on a NO3 test board."""

import argparse
import time

from large_bulk import (
    CMD_SM3_BULK,
    CMD_SM4_BULK,
    DEFAULT_IV,
    ID_TMP_SM4,
    Link,
    build_frame,
    bulk_request,
    make_data,
    maybe_relaunch,
    read_response,
    recover_key,
    sm3_ref,
    sm4_cbc_encrypt,
    sm4_ecb_encrypt,
)
from common.link import CMD_GENKEY, CMD_PING


def write_part(link, part):
    if link.ser.write(part) != len(part):
        raise AssertionError("short serial write")
    link.ser.flush()
    return time.monotonic()


def check_ping(link):
    # An abandoned frame must leave the receive queue clear and accept a fresh command.
    assert not link.ser.in_waiting, "unexpected response before PING"
    response = link.command(CMD_PING, timeout=1.5)
    assert response is not None and response[1:3] == (0, b""), "PING did not recover"


def check_timeouts(link, cmd, small_payload, reference):
    frame = build_frame(cmd, small_payload)

    # The frame survives multiple pauses below the idle limit, even past one second in total.
    start = write_part(link, frame[:4])
    time.sleep(0.65)
    write_part(link, frame[4:7])
    time.sleep(0.65)
    write_part(link, frame[7:])
    status, output, _ = read_response(link.ser, cmd, 2.0)
    assert status == 0 and output == reference
    print(f"0x{cmd:02X}: pauses across {time.monotonic() - start:.3f} s preserved the frame")

    # Both an incomplete length field and an incomplete payload must expire on idle.
    for name, part in (("length", frame[:4]), ("payload", frame[:7])):
        last = write_part(link, part)
        time.sleep(1.20)
        waited = time.monotonic() - last
        check_ping(link)
        print(f"0x{cmd:02X}: incomplete {name} recovered after {waited:.3f} s idle")

    # Keep the gaps below the idle threshold while passing the short frame's total budget.
    start = last = write_part(link, frame[:7])
    largest_gap = 0.0
    for byte in frame[7:10]:
        time.sleep(0.63)
        now = write_part(link, bytes((byte,)))
        largest_gap = max(largest_gap, now - last)
        last = now
    time.sleep(0.35)
    now = time.monotonic()
    largest_gap = max(largest_gap, now - last)
    assert largest_gap < 0.90, "excessive host scheduling delay invalidated the deadline check"
    check_ping(link)
    print(f"0x{cmd:02X}: total deadline recovered at {now - start:.3f} s "
          f"with max idle {largest_gap:.3f} s")


def check_large_transfers(link, key):
    # Exercise the same 16-way split documented for 128 KiB customer transfers.
    data = make_data(128 * 1024)
    status, digest, _ = bulk_request(link, CMD_SM3_BULK, data, 45, writes=16, reads=16)
    assert status == 0 and digest == sm3_ref(data), "128 KiB SM3 digest mismatch"
    print("128 KiB SM3: digest verified")
    for mode, iv, reference in (
        (0, b"", sm4_ecb_encrypt(key, data)),
        (1, DEFAULT_IV, sm4_cbc_encrypt(key, DEFAULT_IV, data)),
    ):
        status, encrypted, _ = bulk_request(link, CMD_SM4_BULK,
                                            bytes((ID_TMP_SM4, mode, 0)) + iv + data,
                                            45, writes=16, reads=16)
        assert status == 0 and encrypted == reference, "128 KiB SM4 ciphertext mismatch"
        status, decrypted, _ = bulk_request(link, CMD_SM4_BULK,
                                            bytes((ID_TMP_SM4, mode, 1)) + iv + encrypted,
                                            45, writes=16, reads=16)
        assert status == 0 and decrypted == data, "128 KiB SM4 plaintext mismatch"
        name = "CBC" if mode else "ECB"
        print(f"128 KiB SM4 {name}: ciphertext and plaintext verified")


def main():
    maybe_relaunch(__file__)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port")
    args = parser.parse_args()
    link = Link(args.port)
    try:
        check_ping(link)
        # Use only the temporary SM4 slot and the existing export helper for the reference key.
        response = link.command(CMD_GENKEY, bytes((ID_TMP_SM4,)))
        assert response is not None and response[1] == 0, "failed to generate temporary key"
        key = recover_key(link, regenerate=False)["key"]
        assert key is not None, "failed to export temporary reference key"
        probe = bytes(range(32))
        check_timeouts(link, CMD_SM3_BULK, probe, sm3_ref(probe))
        check_timeouts(link, CMD_SM4_BULK, bytes((ID_TMP_SM4, 0, 0)) + probe,
                       sm4_ecb_encrypt(key, probe))
        check_large_transfers(link, key)
        check_ping(link)
    finally:
        link.close()


if __name__ == "__main__":
    main()
