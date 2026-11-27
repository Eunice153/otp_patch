"""Build the compressed QSH OTP driver for physical OTP."""
import argparse
from bisect import bisect_left
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import zlib

DRIVER = Path(__file__).resolve().parent
ROOT = DRIVER.parent
DEFAULT_SDK = ROOT / "build" / "no3" / "sdk_a1aa15141050"

ARCH = ["-mabi=ilp32f", "-march=rv32imafc_zifencei_xtheade"]
OPT_FLAGS = [
    "-Oz", "-fno-tree-tail-merge", "-flto", "-finline-functions-called-once",
    "-fno-if-conversion", "-fno-tree-dominator-opts",
    "-fno-reorder-functions",
    # The trap entry owns s11. The other flags reduce the packed V2 image.
    "-ffixed-s11", "-fno-caller-saves", "-fno-move-loop-invariants",
    "-mno-explicit-relocs",  # Use the relocations selected for the packed V2 image.
]
EXPANDED = 0x1011C000
OTPCOPY = 0x1013F14E
OTP_CAPACITY = 0xD00
ROM_LIMIT = 0xBB40
LITERAL, LOCAL, ROM = range(3)
DISTANCE_ORDER = 6
ROM_ADDRESS_BITS = 15
RUN_LIMIT = 0x80

PATCH_INCLUDES = ['bootloader/boot_ram/qsh', 'hal_driver/inc', 'hal_driver/api',
                  'hal_driver/api/otbn', 'module/common', 'module/crc', 'module/debug',
                  'module/debug/mini-printf', 'module/debug/RTT', 'module/debug/semihosting/riscv',
                  'module/static_buffer', 'module/micro-ecc', 'soc', 'soc/rv32',
                  'soc/rv32/qsh', 'soc/rv32/qsh/include', 'soc/rv32/csi2', 'soc/rv32/csi2/include',
                  'soc/rv32/csi2/include/core']
PATCH_FLAGS = ['-std=c11', '-mabi=ilp32f', '-march=rv32imafc_zifencei_xtheade',
               '-mshorten-memrefs', '-mstrict-align', '-msave-restore', '-malign-data=natural',
               '-g', '-ffunction-sections', '-fdata-sections', '-fstrict-volatile-bitfields',
               '-fno-common', '-Wall', '-Os', '-fno-inline-functions-called-once',
               '-fno-inline-small-functions', '-nostdlib', '-DQSH', '-DGLOBAL_OUTPUT_LVL=0',
               '-DNDEBUG']

# The V2 dispatch table references these functions from inline assembly.
RETAIN = (
    "Set_password", "Check_password", "GenerateKey", "StoreKey", "Load_sram_otp",
    "DestroyKey", "GetPubKey", "LoadPublicKey", "ExportKey", "ImportKey",
    "SM2_encrypt", "SM2_decrypt", "SM2_sign", "SM2_verify", "SM3_cal",
    "SM4_enc_dec_process", "Security_TRNG_SelfTest", "v2_identity_read",
    "v2_sm4_kat", "v2_check_request",
)


def tool(tc, name):
    return tc / ("riscv64-unknown-elf-" + name)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2) + "\n")


def run(directory, args, env=None, log="build.log"):
    command = list(map(str, args))
    with (directory / log).open("a") as stream:
        print(json.dumps(command), file=stream, flush=True)
        subprocess.run(command, cwd=directory, env=env, stdout=stream,
                       stderr=subprocess.STDOUT, check=True)


def rom_bytes():
    rom = bytearray(ROM_LIMIT)
    valid = bytearray(ROM_LIMIT)
    reference = (ROOT / "tools" / "qsh_rom.txt").read_text()
    rows = re.findall(
        r"^\s*([0-9a-f]+):\t([0-9a-f]{4}|[0-9a-f]{8})[ \t]+\S", reference, re.M)
    # Data rows list a series of little-endian halfwords before the ASCII column.
    rows += re.findall(
        r"^\s*([0-9a-f]+):\t([0-9a-f]{4}(?: [0-9a-f]{4})+)[ \t]{2,}.*$",
        reference, re.M)
    for address, values in rows:
        offset = int(address, 16) - 0x01000000
        raw = b"".join(bytes.fromhex(value)[::-1] for value in values.split())
        if 0 <= offset <= ROM_LIMIT - len(raw):
            rom[offset:offset + len(raw)] = raw
            valid[offset:offset + len(raw)] = bytes([1]) * len(raw)
    return bytes(rom), bytes(valid)


# 计算一个带固定低位的 Elias 整数编码需要的控制位数。
def number_cost(value, order=0):
    high = (value + (1 << order) - 1) >> order
    return high.bit_length() * 2 - 1 + order


# 按重复串长度选择解压器能识别的本地匹配前缀。
def local_prefix_cost(length):
    if length == 2:
        return 1
    if length <= 4:
        return 3
    return 3 + number_cost(length - 4)


def select_tokens(data, rom, valid):
    """Find a minimum-bit path for both states of the decoder."""
    rom_index = defaultdict(list)
    for start in range(len(rom) - 3):
        if start % 2 == 0 and all(valid[start:start + 4]):
            rom_index[rom[start:start + 4]].append(start)
    local_index = defaultdict(list)
    for start in range(len(data) - 1):
        local_index[data[start:start + 2]].append(start)

    size = len(data)
    any_cost = [0] * (size + 1)
    match_cost = [0] * (size + 1)
    any_token = [None] * size
    match_token = [None] * size
    for pos in range(size - 1, -1, -1):
        limit = min(RUN_LIMIT, size - pos)
        literal = min((1 + number_cost(length, 1) + length * 8 + match_cost[pos + length],
                       LITERAL, length, pos) for length in range(1, limit + 1))
        best_match = (10**9, ROM, 0, 0)
        candidates = local_index[data[pos:pos + 2]]
        longest = 0
        for start in reversed(candidates[:bisect_left(candidates, pos)]):
            distance = pos - start
            if distance % 2:
                continue
            length = 2
            while length < limit and data[start + length] == data[pos + length]:
                length += 1
            for run in range(max(2, longest + 1), length + 1):
                score = (local_prefix_cost(run) + number_cost(distance // 2, DISTANCE_ORDER)
                         + any_cost[pos + run])
                best_match = min(best_match, (score, LOCAL, run, distance))
            longest = max(longest, length)

        longest = 0
        for start in rom_index[data[pos:pos + 4]]:
            length = 4
            while (length < min(limit, len(rom) - start) and valid[start + length]
                   and rom[start + length] == data[pos + length]):
                length += 1
            for run in range(max(4, longest + 1), length + 1):
                score = 3 + number_cost(run - 3) + ROM_ADDRESS_BITS + any_cost[pos + run]
                best_match = min(best_match, (score, ROM, run, start))
            longest = max(longest, length)

        match_cost[pos], *match_token[pos] = best_match
        any_cost[pos], *any_token[pos] = min(literal, (best_match[0] + 1, *best_match[1:]))

    return any_token, match_token, any_cost[0]


# 打包控制位和字面数据。字面数据放在对应控制字节之后。
class BitStream:
    def __init__(self):
        self.data = bytearray()
        self.bit_slot = 0
        self.bits_used = 0

    def write_bit(self, bit):
        if self.bits_used == 0:
            self.bit_slot = len(self.data)
            self.data.append(0)
        self.data[self.bit_slot] |= (bit & 1) << self.bits_used
        self.bits_used = (self.bits_used + 1) & 7

    def write_bits(self, value, count):
        for bit in range(count - 1, -1, -1):
            self.write_bit(value >> bit)

    # 先写高位的 Elias 编码，再写指定数量的低位。
    def write_number(self, value, order=0):
        biased = value + (1 << order) - 1
        high = biased >> order
        for bit in range(high.bit_length() - 2, -1, -1):
            self.write_bit(0)
            self.write_bit(high >> bit)
        self.write_bit(1)
        self.write_bits(biased, order)


# 把最省位的匹配序列写入流，同时记录会读到的 ROM 字节。
def encode(data, rom, valid):
    any_token, match_token, bit_cost = select_tokens(data, rom, valid)
    stream = BitStream()
    dictionary = {}
    pos = 0
    after_literal = False
    while pos < len(data):
        kind, length, reference = (match_token if after_literal else any_token)[pos]
        if not after_literal:
            stream.write_bit(kind != LITERAL)
        if kind == LITERAL:
            stream.write_number(length, 1)
            stream.data.extend(data[pos:pos + length])
        elif kind == LOCAL:
            if length == 2:
                stream.write_bit(1)
            else:
                stream.write_bit(0)
                stream.write_bit(length >= 5)
                stream.write_bit(length == 4)
                if length >= 5:
                    stream.write_number(length - 4)
            stream.write_number(reference // 2, DISTANCE_ORDER)
        else:
            stream.write_bits(0b011, 3)
            stream.write_number(length - 3)
            stream.write_bits(reference // 2, ROM_ADDRESS_BITS)
            dictionary.update({i: rom[i] for i in range(reference, reference + length)})
        pos += length
        after_literal = kind == LITERAL

    assert len(stream.data) == (bit_cost + 7) // 8
    return bytes(stream.data), dictionary


# 在上位机复现解压器，核对压缩结果能逐字节还原输入。
def decode(encoded, rom, expanded_size):
    data = bytearray()
    cursor, reservoir = 0, 1

    def read_bit():
        nonlocal cursor, reservoir
        if reservoir == 1:
            reservoir = 0x100 | encoded[cursor]
            cursor += 1
        bit = reservoir & 1
        reservoir >>= 1
        return bit

    def read_bits(count, initial=0):
        value = initial
        for _ in range(count):
            value = value * 2 + read_bit()
        return value

    def read_number(order=0):
        high = 1
        while not read_bit():
            high = high * 2 + read_bit()
        return read_bits(order, high) + 1 - (1 << order)

    after_literal = False
    while len(data) < expanded_size:
        if not after_literal and not read_bit():
            length = read_number(1)
            data.extend(encoded[cursor:cursor + length])
            cursor += length
            after_literal = True
            continue
        after_literal = False

        if read_bit():
            length = 2
        elif not read_bit():
            length = 3 + read_bit()
        elif not read_bit():
            length = 4 + read_number()
        else:
            length = 3 + read_number()
            start = 2 * read_bits(ROM_ADDRESS_BITS)
            data.extend(rom[start:start + length])
            continue
        distance = 2 * read_number(DISTANCE_ORDER)
        for _ in range(length):
            data.append(data[-distance])

    assert cursor == len(encoded)
    return bytes(data)


# 读取 ELF 入口和符号表，定位压缩流在镜像中的起止位置。
def read_decoder_elf(path):
    data = path.read_bytes()
    if data[:7] != b'\x7fELF\x01\x01\x01':
        raise ValueError("expected little-endian ELF32")
    header = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
    if header[:2] != (2, 243):
        raise ValueError("expected RISC-V executable")

    entry, section_offset = header[3], header[5]
    section_size, section_count = header[10:12]
    sections = [
        struct.unpack_from("<10I", data, section_offset + i * section_size)
        for i in range(section_count)
    ]
    symbols = {}
    for section in sections:
        if section[1] != 2:  # SHT_SYMTAB
            continue
        offset, length, strings_index = section[4:7]
        strings_offset, strings_length = sections[strings_index][4:6]
        strings = data[strings_offset:strings_offset + strings_length]
        for symbol_offset in range(offset, offset + length, section[9]):
            name_offset, address, _, info, _, index = struct.unpack_from("<IIIBBH", data, symbol_offset)
            name = strings[name_offset:].split(b'\0', 1)[0].decode()
            if index and name in ("packed", "packed_end"):
                symbols[name] = address
            elif not index and name and info >> 4 != 2:  # STB_WEAK
                raise ValueError(f"unresolved symbol: {name}")
    return entry, symbols


# 压缩 V2，编译带长度和 CRC 的解压器，并记录镜像总大小。
def pack_v2(directory, tc):
    expanded = (directory / "expanded.bin").read_bytes()
    rom, valid = rom_bytes()
    encoded, dictionary = encode(expanded, rom, valid)
    assert decode(encoded, rom, len(expanded)) == expanded

    (directory / "short-data.bin").write_bytes(encoded)
    write_json(directory / "dictionary-bytes.json", dictionary)
    decoder_linker = directory / "decoder.ld"
    linker = decoder_linker.read_text()
    if "v2_expanded_entry =" not in linker:
        decoder_linker.write_text(linker + "\n" + f"v2_expanded_entry = {EXPANDED:#x};\n")
    crc = zlib.crc32(expanded)
    # 复制固定汇编，用编译参数传入本次镜像的输出上界和 CRC。
    shutil.copy2(DRIVER / "decoder_bits.S", directory / "decoder.S")
    run(directory, [tool(tc, "gcc"), *ARCH, "-nostdlib", "-T", "decoder.ld",
                         f"-DV2_EXPANDED_END={EXPANDED + len(expanded):#x}",
                         f"-DV2_EXPANDED_CRC={crc:#x}",
                         "-Wl,-Map=decoder.map", "-o", "decoder.elf", "decoder.S"])
    run(directory, [tool(tc, "objcopy"), "-O", "binary", "decoder.elf", "v2-sram.bin"])

    image = (directory / "v2-sram.bin").read_bytes()
    entry, symbols = read_decoder_elf(directory / "decoder.elf")
    assert entry == OTPCOPY
    decoder_size = symbols["packed"] - entry
    assert image[decoder_size:] == encoded
    assert symbols["packed_end"] == entry + len(image)
    info = {
        "expanded_bytes": len(expanded),
        "expanded_crc32": hex(crc),
        "packed_bytes": len(encoded),
        "decoder_bytes": decoder_size,
        "total_bytes": len(image),
        "remaining_otp_bytes": OTP_CAPACITY - len(image),
        "payload_crc32": hex(zlib.crc32(image)),
        "sha256": digest(image),
        "rom_dictionary_bytes": len(dictionary),
    }
    write_json(directory / "size.json", info)
    print(directory.name, info, flush=True)
    return len(image)


def write_rom_helpers(directory):
    """Copy only self-contained ROM save/restore and memory routines."""
    rom, valid = rom_bytes()
    sections = []
    for name, start, end in (("save", 0xB9EA, 0xBA42), ("memory", 0xBAEE, 0xBB40)):
        if not all(valid[start:end]):
            raise ValueError(f"incomplete ROM routine bytes: {name}")
        label = f"v2_rom_{name}"
        instructions = [
            f'.pushsection .text.rom_{name},"ax",@progbits',
            f".globl {label}",
            f"{label}:",
        ]
        for offset in range(start, end, 16):
            values = ", ".join(f"{value:#04x}" for value in rom[offset:min(offset + 16, end)])
            instructions.append(f".byte {values}")
        instructions.append(".popsection")
        asm = "".join("    " + json.dumps(line + '\n') + '\n' for line in instructions)
        sections.append("__asm__(" + '\n' + asm + ");")
    (directory / "v2_rom_helpers.inc").write_text('\n'.join(sections) + '\n', encoding="ascii")


# 把当前源码、链接脚本和 ROM 封装放入构建目录。
def prepare_v2(directory, sdk, rom_symbols):
    directory.mkdir(parents=True, exist_ok=True)
    for name in ("otp_patch.c", "otp_patch.h", "otp_patch.ld", "decoder.ld", "v2_swint_request.h"):
        shutil.copy2(DRIVER / name, directory / name)
    shutil.copy2(rom_symbols, directory / "rom_sym.ld")
    write_rom_helpers(directory)
    return [*PATCH_FLAGS, f"-I{directory}", *(f"-I{sdk / name}" for name in PATCH_INCLUDES)]


# 用芯片对应的工具链和 SDK 编译 V2。
def compile_v2(directory, tc, flags):
    run(directory, [tool(tc, "gcc"), *flags, *OPT_FLAGS, "-c", "otp_patch.c", "-o", "v2.o"])


# 按目标 SRAM 地址链接 V2，并只提取需要压缩的 .text。
def link_v2(directory, tc, flags):
    run(directory, [tool(tc, "gcc"), *flags, *OPT_FLAGS, *(f"-Wl,-u,{name}" for name in RETAIN),
                    "-T", "otp_patch.ld", "-T", "rom_sym.ld",
                    "-Wl,-Map=expanded.map", "-o", "expanded.elf", "v2.o"])
    run(directory, [tool(tc, "objcopy"), "-O", "binary", "-j", ".text",
                    "expanded.elf", "expanded.bin"])


def add_build_arguments(parser, default_output):
    parser.add_argument("--output", type=Path, default=default_output)
    parser.add_argument("--toolchain", type=Path,
                        help="toolchain bin directory (default: find riscv64-unknown-elf-gcc in PATH)")
    parser.add_argument("--sdk", type=Path, default=DEFAULT_SDK,
                        help="directory of the compatible SDK snapshot")


def resolve_build_paths(parser, args):
    toolchain = args.toolchain
    if toolchain is None:
        compiler = shutil.which("riscv64-unknown-elf-gcc")
        if compiler is None:
            parser.error("riscv64-unknown-elf-gcc not found in PATH; set PATH or use --toolchain")
        toolchain = Path(compiler).parent
    return args.output.resolve(), toolchain.resolve(), args.sdk.resolve()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--target", choices=("formal",),
                        help="build the formal OTP driver (the default)")
    add_build_arguments(parser, ROOT / "build" / "v2-compressed")
    output, tc, sdk = resolve_build_paths(parser, parser.parse_args())
    directory = output / "formal"
    flags = prepare_v2(directory, sdk, DRIVER / "rom_sym.ld")
    compile_v2(directory, tc, flags)
    link_v2(directory, tc, flags)
    # 按解压器和压缩数据的总和检查可烧录空间。
    if pack_v2(directory, tc) > OTP_CAPACITY:
        raise ValueError("V2 exceeds the OTP region 0x300–0xFFF")


if __name__ == "__main__":
    main()
