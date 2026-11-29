"""Fill the 0x120–0x17F configuration in an ECO OTP image."""
import argparse
from pathlib import Path
import re
import zlib


CONFIG_START = 0x120
CONFIG_END = 0x180
PATCH_START = 0x300
OTP_CAPACITY = 0x1000


def read_config(path):
    data = path.read_bytes()
    if path.suffix.lower() == ".h":
        # Keep the initializer order and exclude address comments from the data.
        source = re.sub(rb"/\*.*?\*/|//[^\n]*", b"", data, flags=re.S)
        arrays = re.findall(rb"\buint8_t\s+\w+\s*\[\s*\d*\s*\]\s*=\s*\{([^{}]*)\}\s*;", source)
        if len(arrays) != 1:
            raise ValueError("expected one uint8_t array in the configuration header")
        initializer = arrays[0].strip()
        if initializer.endswith(b","):
            initializer = initializer[:-1]
        values = [value.strip() for value in initializer.split(b",")]
        if not all(re.fullmatch(rb"0[xX][0-9a-fA-F]{2}", value) for value in values):
            raise ValueError("expected comma-separated hexadecimal bytes in the configuration array")
        data = bytes(int(value, 16) for value in values)
    if len(data) != CONFIG_END - CONFIG_START:
        raise ValueError("configuration must be exactly 96 bytes")
    return data


def merge_image(image, config):
    # Check the ECO header and the ROM's patch CRC before changing the config.
    if not PATCH_START < len(image) <= OTP_CAPACITY or image[0x08D] * 32 != PATCH_START:
        raise ValueError("expected a complete ECO OTP image with the patch at 0x300")
    patch_length = int.from_bytes(image[0x08E:0x090], "little")
    patch_crc = int.from_bytes(image[0x0D8:0x0DC], "little")
    patch_end = PATCH_START + patch_length
    if not patch_length or patch_end > len(image) or zlib.crc32(image[PATCH_START:patch_end]) != patch_crc:
        raise ValueError("ECO OTP patch length or CRC32 is invalid")

    # The merged BIN uses OTP offsets directly, so later bytes keep their positions.
    return image[:CONFIG_START] + config + image[CONFIG_END:]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="ECO merged OTP BIN")
    parser.add_argument("config", type=Path, help="96-byte BIN or uint8_t array header")
    parser.add_argument("output", type=Path, help="path for the new merged BIN")
    args = parser.parse_args()

    try:
        merged = merge_image(args.image.read_bytes(), read_config(args.config))
        # Creating a new file keeps both input files and existing outputs intact.
        with args.output.open("xb") as stream:
            stream.write(merged)
    except (OSError, ValueError) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")


if __name__ == "__main__":
    main()
