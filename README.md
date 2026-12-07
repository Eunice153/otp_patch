# otp_patch prj

## 从源码构建

### 1. 准备环境

在 WSL 中将项目克隆到 `otp_patch` 目录，进入仓库根目录。准备 Python 3、`venv` 模块、Git 和玄铁 GCC 3.0.1。LS SDK 使用已验证的提交 `a1aa151410506a483260f85bd5de268fce0c9f6c`。正式 NO3 和 Flash 模拟版都使用 `SCons==4.8.1`。

将以下两处示例路径换成本机的 SDK 根目录和工具链 `bin` 目录，然后在同一个 shell 中执行后续命令。`OTP_BUILD_DIR` 默认指向源码仓库的同级目录 `otp-build`，可在执行前指定其他输出目录。

```sh
export SDK_ROOT=/path/to/ls_sdk
export PATH="/path/to/Xuantie-900-gcc-elf-newlib-x86_64-v3.0.1/bin:$PATH"
export OTP_PATCH_ROOT="$(git rev-parse --show-toplevel)"
export OTP_BUILD_DIR="${OTP_BUILD_DIR:-$OTP_PATCH_ROOT/../otp-build}"

python3 -m venv "$OTP_BUILD_DIR/venv"
"$OTP_BUILD_DIR/venv/bin/python" -m pip install "SCons==4.8.1"
export PATH="$OTP_BUILD_DIR/venv/bin:$PATH"
```

### 2. 编译并打包正式 OTP 补丁

```sh
python3 "$OTP_PATCH_ROOT/otp_patch_driver/build_otp_patch.py" \
  --sdk "$SDK_ROOT" --output "$OTP_BUILD_DIR"
```

裸补丁位于 `$OTP_BUILD_DIR/formal/v2-sram.bin`。脚本同时生成正式烧录用的 `$OTP_BUILD_DIR/otp_patch_eco_merged.bin`，其中包含 ROM 使用的补丁索引、长度、CRC32 和补丁载荷。其余字节以 `FF` 填充。

### 3. 编译并打包正式 NO3

```sh
NO3_APP="$OTP_PATCH_ROOT/otp_main_only_full_test_uart_NO3"
"$OTP_BUILD_DIR/venv/bin/python" -m SCons -Q -j4 -C "$NO3_APP" sdk_root="$SDK_ROOT"
install -m 0644 "$NO3_APP/build/qsh/otp_main_only_full_test_uart_NO3_production.bin" "$OTP_BUILD_DIR/"
```

SCons 编译默认的正式版，并调用 SDK 打包工具添加 ROM 启动头。编译中间文件在应用目录的 `build/qsh/`，用于烧录的 `otp_main_only_full_test_uart_NO3_production.bin` 已放到 `$OTP_BUILD_DIR/`，与实体 OTP 合并 BIN 配套。

### 4. 构建 Flash 模拟 OTP 测试镜像

需要在模拟 OTP 上跑测试时，使用以下命令生成空白和预置两种镜像。

```sh
python3 "$OTP_PATCH_ROOT/tools/build_flash_boot_mock_otp.py" \
  --sdk "$SDK_ROOT" --scons-python "$OTP_BUILD_DIR/venv/bin/python" \
  --otp-fixture both --output "$OTP_BUILD_DIR"
```

输出分别是 `$OTP_BUILD_DIR/flash/no3-flash-test.bin` 和 `$OTP_BUILD_DIR/flash-seeded/no3-flash-test.bin`。

## 使用与验证

正式和模拟 NO3 均按参考 ROM 交接时的 25 MHz 时钟计算 UART 分频。主机串口使用 115200 8N1。

### 使用正式 BIN

可使用上节编译生成的两份正式 BIN，也可直接使用下表链接的仓库成品。两份文件配套用于与 `tools/qsh_rom.txt` 匹配的 QSH ECO 样片。

| 固件 | 写入位置 | 内容 |
| --- | --- | --- |
| [实体 OTP 合并 BIN](otp_patch_driver/otp_patch_eco_merged.bin) | 文件偏移与整片 OTP 偏移一致 | 4,088 字节，已合入索引、长度、CRC32 和补丁载荷 |
| [正式 NO3 应用](otp_main_only_full_test_uart_NO3/otp_main_only_full_test_uart_NO3_production.bin) | Flash 偏移 `0x0000` | 8,032 字节，含 256 字节 ROM 启动头，程序入口为 `0x10000000` |

`otp_patch_driver/otp_patch.bin` 供旧 Ali 工具使用。本节的 ECO 配套固件以上表链接为准。

- 已固化与当前版本配套的 OTP 补丁的板卡，只更新上表中的 NO3 应用。
- 首次固化使用空补丁区的板卡。量产工具按合并 BIN 中的偏移提取数据，先写入并回读 Flash 镜像，再写入 OTP 补丁、长度和 CRC32。其余 `FF` 字节是保留填充，跳过这些位置。
- 补丁从 `0x300` 开始，共 3,320 字节，由 274 字节自解压引导和 3,046 字节压缩补丁组成。长度字段在 `0x08E`，值为 `0x0CF8`。对补丁载荷计算的 CRC32 在 `0x0D8`，值为 `0x8CAFD7D7`。两个字段按小端存放。
- 确认回读正确后，最后写入合并 BIN 中 `0x08D` 的索引 `0x18`，启用偏移 `0x300` 的补丁。
- 切到正常 Flash 启动并复位。串口用 115200 8N1，发送 `5A 01 00 00` 检查 PING，应答为 `5A 01 00 00 00`。发送 `5A 04 00 00` 检查 GET_INFO，正式版应答为 `5A 04 00 00 04 01 00 1A 00`。更多用例见 [NO3 串口测试命令](test_file/NO3串口测试命令.md)。

需要同时固化 OTP 的 `0x120–0x17F` 时，可从 96 字节 BIN 或包含单个 `uint8_t` 十六进制数组的头文件生成新的合并 BIN。

```bash
python3 tools/merge_otp_config.py otp_patch_driver/otp_patch_eco_merged.bin \
  /path/to/otp_config.h /path/to/otp_merged_with_config.bin
```

烧写工具需将合并 BIN 中从 `0x120` 开始的 96 字节单独列入 OTP 写入并回读，确认后再写启用索引。NO3 的 Flash BIN 仍按上表写入。

### 模拟 OTP

将 `flash/no3-flash-test.bin`（空白）或 `flash-seeded/no3-flash-test.bin`（预置）写入 Flash 后复位。ROM 先加载引导代码和模拟 V2。V2 接管中断后，通过 ROM 读取并校验独立的 NO3 启动头和程序，然后交给 NO3 处理看门狗。`--otp-identity` 可选择 `programmed`、`blank` 或 `protected` 来验证 UID 和批次号读取。串口操作见 [NO3 README](otp_main_only_full_test_uart_NO3/README.md)。

### 串口验收

- 手工使用串口助手。选择板卡对应的 COM 口，设为 115200 8N1，关闭流控，发送和接收均选 HEX。PING、GET_INFO 通过后发 `5A 50 00 00` 执行四项自检。全通过时应答为 `5A 50 00 00 04 00 00 00 00`。各条手工测试见 [空片验证与串口测试顺序](test_file/NO3空片验证与串口测试顺序.md) 第 1 节起。
- 自动化从仓库根目录运行 Python 测试脚本。脚本依赖 `pyserial`。将示例的 `COM19` 换成板卡实际端口。空片一键命令串见测试顺序第 0.2 节，128 KB 大帧测试见第 0.3 节。

```sh
python test_tools/指令自检/selftest.py COM19 --mask 0x0008
python otp_main_only_full_test_uart_NO3/test_tools/sm4_slot_test.py COM19 --runs 0 --gcm
```
