"""Build the QSH Flash test image with simulated OTP and the NO3 test app."""
import argparse
from bisect import bisect_left
from collections import defaultdict
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import zlib

ROOT = Path(__file__).resolve().parents[1]
DRIVER = ROOT / "otp_patch_driver"
NO3_NAME = "otp_main_only_full_test_uart_NO3"
NO3_APP = ROOT / NO3_NAME
NO3_BUILD = ROOT / "build" / "no3"
FLASH_TEST = ROOT / "tools" / "flash_boot_mock_otp"
SUPPORT = FLASH_TEST / "mock_otp_support"
FLASH_LOADER = FLASH_TEST / "flash_loader"
FLASH_LOAD_ADDRESS = 0x10080000
FLASH_WINDOW = 0x4000
FLASH_IMAGE = "no3-flash-test.bin"

ARCH = ["-mabi=ilp32f", "-march=rv32imafc_zifencei_xtheade"]
OPT_FLAGS = [
    "-Oz", "-fno-tree-tail-merge", "-flto", "-finline-functions-called-once",
    "-fno-if-conversion", "-fno-if-conversion2", "-fno-tree-dominator-opts",
    "-fno-reorder-functions", "-fno-reorder-blocks",
    # The trap entry owns s11. The other flags reduce the packed V2 image.
    "-ffixed-s11", "-fno-caller-saves", "-fno-move-loop-invariants",
    "-mno-explicit-relocs",  # Use the relocations selected for the packed V2 image.
]
EXPANDED = 0x1011C000
OTPCOPY = 0x1013F14E
PACKED_SRAM_END = 0x1013FF80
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


def read_elf(path):
    data = path.read_bytes()
    if data[:7] != b'\x7fELF\x01\x01\x01':
        raise ValueError("expected little-endian ELF32")
    header = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
    if header[:2] != (2, 243):
        raise ValueError("expected RISC-V executable")

    entry, section_offset = header[3], header[5]
    section_size, section_count, names_index = header[10:13]
    section_headers = [
        struct.unpack_from("<10I", data, section_offset + i * section_size)
        for i in range(section_count)
    ]
    names_offset, names_length = section_headers[names_index][4:6]
    names = data[names_offset:names_offset + names_length]
    sections, symbols = [], {}
    for section in section_headers:
        name_offset, section_type, flags, address, offset, length = section[:6]
        name = names[name_offset:].split(b'\0', 1)[0].decode()
        sections.append(dict(name=name, flags=flags, address=address, size=length))
        if section_type != 2:  # SHT_SYMTAB
            continue
        strings_offset, strings_length = section_headers[section[6]][4:6]
        strings = data[strings_offset:strings_offset + strings_length]
        for symbol_offset in range(offset, offset + length, section[9]):
            name_offset, address, _, info, _, index = struct.unpack_from("<IIIBBH", data, symbol_offset)
            symbol = strings[name_offset:].split(b'\0', 1)[0].decode()
            if index and symbol:
                symbols[symbol] = address
            elif not index and symbol and info >> 4 != 2:  # STB_WEAK
                raise ValueError(f"unresolved symbol: {symbol}")
    return entry, sections, symbols


# 校验加给 ROM 的 Flash 镜像头和实际负载一致。
def check_header(image, payload, entry):
    if len(image) != 256+len(payload):
        raise ValueError('unexpected application image size')
    if struct.unpack_from('<5I',image) != (0xa5a53c3c,0x5a5ac3c3,256,len(payload),1):
        raise ValueError('application header mismatch')
    if image[20:24] != b'\0'*4 or struct.unpack_from('<I',image,248)[0] != entry:
        raise ValueError('unexpected mode or execution address')
    if struct.unpack_from('<I',image,252)[0] != zlib.crc32(image[:252]):
        raise ValueError('header CRC mismatch')
    if image[256:] != payload:
        raise ValueError('application payload mismatch')


# 核对模拟启动入口、映射范围以及工作区地址。
def check_layout(entry, sections, symbols):
    if entry != 0x10000000 or symbols['Reset_Handler'] != entry:
        raise ValueError('wrong application entry')
    if (symbols['__StackLimit'],symbols['__StackTop']) != (0x100f8000,0x10100000):
        raise ValueError('wrong stack reservation')
    if symbols['__global_pointer$'] != 0x10138800:
        raise ValueError('ROM gp contract changed')
    if symbols['__bss_end__'] > symbols['__StackLimit']:
        raise ValueError('application data overlaps stack')
    for s in sections:
        if not s['flags'] & 2 or not s['size']:
            continue
        if not 0x10000000 <= s['address'] < s['address']+s['size'] <= 0x10100000:
            raise ValueError('section outside user RAM: '+s['name'])
        if s['name'] != '.stack' and s['address']+s['size'] > symbols['__StackLimit']:
            raise ValueError('section overlaps stack: '+s['name'])


def rom_bytes():
    rom = bytearray(ROM_LIMIT)
    valid = bytearray(ROM_LIMIT)
    reference = (ROOT / "tools" / "qsh_rom.txt").read_text()
    for address, value in re.findall(
            r"^\s*([0-9a-f]+):\t([0-9a-f]{4}|[0-9a-f]{8})[ \t]+\S", reference, re.M):
        offset = int(address, 16) - 0x01000000
        raw = bytes.fromhex(value)[::-1]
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
    entry, _, symbols = read_elf(directory / "decoder.elf")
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


def link_v2(directory, tc, flags, *, extra_scripts=(), extra_objects=()):
    run(directory, [tool(tc, "gcc"), *flags, *OPT_FLAGS, *(f"-Wl,-u,{name}" for name in RETAIN),
                    *extra_scripts, "-T", "otp_patch.ld", "-T", "rom_sym.ld",
                    "-Wl,-Map=expanded.map", "-o", "expanded.elf", "v2.o", *extra_objects])
    run(directory, [tool(tc, "objcopy"), "-O", "binary", "-j", ".text",
                    "expanded.elf", "expanded.bin"])


def add_build_arguments(parser, default_output):
    parser.add_argument("--output", type=Path, default=default_output)
    parser.add_argument("--toolchain", type=Path,
                        help="toolchain bin directory (default: find riscv64-unknown-elf-gcc in PATH)")
    parser.add_argument("--sdk", type=Path, default=NO3_BUILD / "sdk_a1aa15141050",
                        help="directory of the compatible SDK snapshot")


def resolve_build_paths(parser, args):
    toolchain = args.toolchain
    if toolchain is None:
        compiler = shutil.which("riscv64-unknown-elf-gcc")
        if compiler is None:
            parser.error("riscv64-unknown-elf-gcc not found in PATH; set PATH or use --toolchain")
        toolchain = Path(compiler).parent
    return args.output.resolve(), toolchain.resolve(), args.sdk.resolve()


TEST_UID = bytes.fromhex("13579bd2468ace10")
TEST_LOT = bytes.fromhex("0622041501020304")
TEST_SM2_SCALARS = (3, 4)
TEST_SM4_KEY = bytes.fromhex("0123456789abcdeffedcba9876543210")

# SM3 digests of the fixed test inputs above, recorded with the fixture values.
TEST_AUTH_SM3 = bytes.fromhex("0a8aa5c53dcc7c95d1ce1d54ae8198944f3c9281bfcece538c120bd1c6e6d1f3")
TEST_KEY_SM3_PREFIXES = (
    bytes.fromhex("ae94993e"),
    bytes.fromhex("f6edf685"),
    bytes.fromhex("13bcec3a"),
)


def c_array(name, values):
    lines = [", ".join(f"0x{x:02X}" for x in values[i:i + 8]) for i in range(0, len(values), 8)]
    return f"static const uint8_t {name}[{len(values)}] = {{\n\t" + ",\n\t".join(lines) + "\n};\n"


# 身份数据和口令、密钥记录可分别配置为空白。
def fixture_header(seeded, identity_blank):
    uid = bytes([0xFF] * len(TEST_UID)) if identity_blank else TEST_UID
    lot = bytes([0xFF] * len(TEST_LOT)) if identity_blank else TEST_LOT
    # 同一份保护判断用于模拟 V2 和 SRAM OTP HAL，只有 HAL 需要存储数据。
    header = """/* 默认开放读取。测试构建可按每 32 字节一位设置模拟读保护。 */
#ifndef MOCK_OTP_READ_FORBIDDEN
#define MOCK_OTP_READ_FORBIDDEN 0u
#endif

/**
 * @brief 判断读取涉及的模拟 OTP 块是否受读保护。
 * @param start 低 1 KiB 内的 32 字节对齐起始偏移。
 * @param span 本次读取覆盖的字节数，取 32 或 64。
 * @return 任一块受保护时返回 true，否则返回 false。
 */
static inline bool v2_otp_read_is_masked(uint32_t start, uint32_t span)
{
    return ((MOCK_OTP_READ_FORBIDDEN >> (start / 32)) & (span / 16 - 1u)) != 0;
}

#ifdef MOCK_OTP_STORAGE_FIXTURE
"""
    header += c_array("test_uid", uid) + c_array("test_lot", lot)
    if seeded:
        keys = (*(scalar.to_bytes(32, "big") for scalar in TEST_SM2_SCALARS), TEST_SM4_KEY)
        # Password: digest + commit byte. Each key: value + digest prefix + commit byte.
        records = TEST_AUTH_SM3 + bytes(1)
        records += b"".join(key + digest + bytes(1)
                            for key, digest in zip(keys, TEST_KEY_SM3_PREFIXES))
        if len(records) != 0x80:
            raise ValueError("Unexpected simulated OTP record size")
        # The mock stores the complement: zero bits represent erased OTP.
        header += "#define MOCK_OTP_SEEDED 1\n"
        header += c_array("persistent_fixture", bytes(value ^ 0xFF for value in records))
    return header + "#endif\n"


# 把 V2 与 SRAM 中的模拟 OTP HAL 和启动校验一起编译。
def build_mock_v2(directory, tc, sdk, *, fixture_seeded=False,
                  identity_fixture="programmed"):
    flags = prepare_v2(directory, sdk, SUPPORT / "rom_sym.ld")
    # 只替换模拟构建副本的硬件 OTP 段，共用其余 V2 代码。
    source = directory / "otp_patch.c"
    code = source.read_text(encoding="utf-8")
    hardware_otp = '#include "ls_msp_otp_ctrl.h"\n'
    rom_helpers = '#include "v2_rom_helpers.inc"\n'
    if code.count(hardware_otp) != 1 or code.count(rom_helpers) != 1:
        raise ValueError("Cannot locate the hardware OTP implementation in otp_patch.c")
    start = code.index(hardware_otp)
    end = code.index(rom_helpers, start)
    source.write_text(f'{code[:start]}#include "fixture_values.h"\n\n{code[end:]}',
                      encoding="utf-8")
    if identity_fixture == "protected":
        # 将批次号和 UID 所在块标为受保护，让 V2 和模拟 HAL 使用同一掩码。
        mask = 1 | (1 << (0x170 // 32))
        flags.append(f"-DMOCK_OTP_READ_FORBIDDEN={mask:#x}u")
    support_flags = [*flags, "-mno-save-restore"]
    for name in ("mock_otp.c", "start.S", "support_boot.c", "support.ld"):
        shutil.copy2(SUPPORT / name, directory / name)

    (directory / "fixture_values.h").write_text(fixture_header(fixture_seeded, identity_fixture == "blank"))
    proof_values = directory / "proof_values.h"
    proof_values.write_text("#define V2_EXPANDED_LENGTH 0\n#define V2_EXPANDED_CRC 0\n")
    gcc = tool(tc, "gcc")
    for source in ("mock_otp.c", "start.S", "support_boot.c"):
        run(directory, [gcc, *support_flags, "-c", source, "-o", Path(source).with_suffix(".o")])

    extra_scripts = ("-T", "support.ld")
    extra_objects = ("start.o", "mock_otp.o", "support_boot.o")
    compile_v2(directory, tc, flags)
    link_v2(directory, tc, flags, extra_scripts=extra_scripts, extra_objects=extra_objects)
    expanded = (directory / "expanded.bin").read_bytes()
    proof_values.write_text(f"#define V2_EXPANDED_LENGTH {len(expanded):#x}\n"
                            f"#define V2_EXPANDED_CRC {zlib.crc32(expanded):#x}\n")
    run(directory, [gcc, *support_flags, "-c", "support_boot.c", "-o", "support_boot.o"])
    link_v2(directory, tc, flags, extra_scripts=extra_scripts, extra_objects=extra_objects)
    if (directory / "expanded.bin").read_bytes() != expanded:
        raise ValueError("V2 bytes changed after linking the Flash proof values")
    run(directory, [tool(tc, "objcopy"), "-O", "binary", "-j", ".sram_support",
                    "expanded.elf", "sram-support.bin"])
    pack_v2(directory, tc)


# 用同一工作区的 SWINT 共享接口构建串口测试应用。
def build_no3(directory, tc, sdk, scons_python):
    source = directory / "no3-source"
    app = source / NO3_NAME
    app.mkdir(parents=True, exist_ok=True)
    for path in NO3_APP.iterdir():
        if path.is_file() and (path.suffix in {".c", ".h", ".S", ".ld"} or path.name == "SConstruct"):
            shutil.copy2(path, app / path.name)
    inc = source / DRIVER.name
    inc.mkdir(exist_ok=True)
    for name in ("otp_patch.h", "v2_swint_request.h"):
        shutil.copy2(DRIVER / name, inc / name)
    env = os.environ.copy()
    env["PATH"] = os.pathsep.join((str(scons_python.parent), str(tc), env.get("PATH", os.defpath)))
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    run(app, [scons_python, "-m", "SCons", "-Q", "-j4", "ic=qsh",
              f"sdk_root={sdk}", "sram_test=1"], env)
    elf = app / "build" / "qsh" / f"{NO3_NAME}.elf"
    entry, sections, symbols = read_elf(elf)
    check_layout(entry, sections, symbols)
    run(directory, [tool(tc, "objcopy"), "-O", "binary", elf, "no3-sram.bin"])


# 生成 Flash loader 所需的 V2 启动段及后续读取 NO3 时使用的校验参数。
def write_payload_header(path, addresses, blobs, no3_size, no3_crc):
    lines = ["#define FLASH_SUPPORT_ENTRY 0x10120000u",
             f"#define NO3_IMAGE_BYTES {no3_size}u",
             f"#define NO3_BODY_CRC {no3_crc:#010x}u"]
    descriptors = []
    for index, (name, address) in enumerate(addresses.items()):
        blob = blobs[name]
        symbol = f"payload_{index}"
        lines.append(f"_Alignas(4) static const uint8_t {symbol}[] = {{")
        for offset in range(0, len(blob), 16):
            lines.append("    " + ", ".join(f"{byte:#04x}" for byte in blob[offset:offset + 16]) + ",")
        lines.append("};")
        descriptors.append(f"    {{ {symbol}, {address:#x}u, sizeof({symbol}), {zlib.crc32(blob):#010x}u }},")
    lines += ["static const struct boot_segment segments[] = {", *descriptors, "};", ""]
    path.write_text("\n".join(lines))


# 按 ROM 启动布局组装 loader、模拟 V2 和 NO3 应用。
def pack_flash(directory, tc, sdk):
    segment_addresses = {"sram-support.bin": 0x10120000, "v2-sram.bin": OTPCOPY}
    blobs = {name: (directory / name).read_bytes() for name in segment_addresses}
    if len(blobs["v2-sram.bin"]) > PACKED_SRAM_END - OTPCOPY:
        raise ValueError("compressed patch overlaps the ROM SRAM bitmap")

    # 使用正式打包脚本生成独立 NO3 启动头，供 V2 初始化后的 ROM Flash 路径读取。
    header_tool = sdk / "tools/qsh/header_merge_non_secure.py"
    no3 = (directory / "no3-sram.bin").read_bytes()
    run(directory, [sys.executable, header_tool, "-i", "no3-sram.bin",
                    "-o", "no3-image.bin", "-a", "0x10000000"])
    no3_image = (directory / "no3-image.bin").read_bytes()
    check_header(no3_image, no3, 0x10000000)
    no3_crc = zlib.crc32(no3)
    write_payload_header(directory / "flash_payload.h", segment_addresses, blobs,
                         len(no3_image), no3_crc)
    run(directory, [tool(tc, "gcc"), "-std=c11", *ARCH, "-Os", "-msmall-data-limit=0",
                    "-ffreestanding", "-fno-builtin", "-ffunction-sections", "-fdata-sections",
                    "-nostdlib", "-Wall", "-Werror", f"-I{directory}", "-T",
                    FLASH_LOADER / "flash_start.ld",
                    "-Wl,--gc-sections,--no-relax,--defsym=rom_copy=0x0100bb14",
                    "-Wl,--defsym=rom_crc32=0x0100a42c", "-o", "flash-start.elf",
                    FLASH_LOADER / "flash_start.c"])
    run(directory, [tool(tc, "objcopy"), "-O", "binary", "flash-start.elf", "flash-payload.bin"])
    run(directory, [sys.executable, header_tool, "-i", "flash-payload.bin",
                    "-o", "flash-loader.bin", "-a", "0x10080000"])
    payload = (directory / "flash-payload.bin").read_bytes()
    boot_image = (directory / "flash-loader.bin").read_bytes()
    check_header(boot_image, payload, FLASH_LOAD_ADDRESS)
    entry, _, symbols = read_elf(directory / "flash-start.elf")

    # NO3 独立追加到外层镜像之后，使 ROM 首次加载完全不读取 NO3。
    if symbols["flash_payload_end"] - entry != len(payload) or len(boot_image) % 4:
        raise ValueError("Flash loader end does not match the NO3 header offset")
    image = boot_image + no3_image
    if entry != FLASH_LOAD_ADDRESS or not 256 < len(image) <= FLASH_WINDOW:
        raise ValueError("Flash test image outside its allowed window")
    (directory / FLASH_IMAGE).write_bytes(image)
    segments = {}
    for index, (name, blob) in enumerate(blobs.items()):
        offset = symbols[f"payload_{index}"] - entry
        if offset < 0 or payload[offset:offset + len(blob)] != blob:
            raise ValueError(f"Flash payload differs from {name}")
        segments[name] = {"address": hex(segment_addresses[name]), "size": len(blob),
                          "sha256": digest(blob), "payload_offset": hex(offset),
                          "crc32": hex(zlib.crc32(blob))}
    segments["no3-sram.bin"] = {"address": "0x10000000", "size": len(no3),
                              "sha256": digest(no3), "payload_offset": hex(len(boot_image)),
                              "crc32": hex(no3_crc), "header_flash_offset": hex(len(boot_image))}
    write_json(directory / "image.json", {
        "format": "prot810-reference-flash-test-v2", "boot_image_size": len(boot_image),
        "rom_reference_sha256": digest((ROOT / "tools" / "qsh_rom.txt").read_bytes()),
        "flash_offset": 0, "flash_window": FLASH_WINDOW, "image_size": len(image),
        "flash_image_sha256": digest(image), "entry": hex(entry), "segments": segments,
    })
    print(f"Flash test image {len(image)} bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    add_build_arguments(parser, ROOT / "build" / "flash_boot_mock_otp")
    parser.add_argument("--otp-fixture", choices=("blank", "seeded", "both"), default="blank",
                        help="Flash OTP password and key records at boot")
    parser.add_argument("--otp-identity", choices=("programmed", "blank", "protected"),
                        default="programmed", help="simulated UID and lot read state")
    parser.add_argument("--scons-python", type=Path, default=NO3_BUILD / "venv/bin/python")
    args = parser.parse_args()
    output, tc, sdk = resolve_build_paths(parser, args)
    scons_python = args.scons_python.absolute()
    if args.otp_fixture != "seeded":
        directory = output / "flash"
        build_mock_v2(directory, tc, sdk, identity_fixture=args.otp_identity)
        build_no3(directory, tc, sdk, scons_python)
        pack_flash(directory, tc, sdk)
    if args.otp_fixture != "blank":
        directory = output / "flash-seeded"
        build_mock_v2(directory, tc, sdk, fixture_seeded=True,
                      identity_fixture=args.otp_identity)
        if args.otp_fixture == "both":
            shutil.copy2(output / "flash" / "no3-sram.bin", directory / "no3-sram.bin")
        else:
            build_no3(directory, tc, sdk, scons_python)
        pack_flash(directory, tc, sdk)


if __name__ == "__main__":
    main()
