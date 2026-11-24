# otp_patch prj

1.git clone project with name otp_patch

2.build

进入仓库根目录。将 `SDK_ROOT` 设为 LS SDK 根目录，玄铁 GCC 3.0.1 加入 `PATH`。

```sh
export OTP_PATCH_ROOT="$(git rev-parse --show-toplevel)"
export OTP_BUILD_DIR="$OTP_PATCH_ROOT/../otp-build"

# otp driver
python3 "$OTP_PATCH_ROOT/otp_patch_driver/build_otp_patch.py" \
  --sdk "$SDK_ROOT" --output "$OTP_BUILD_DIR"

# Flash 模拟 OTP
python3 -m venv "$OTP_BUILD_DIR/venv"
"$OTP_BUILD_DIR/venv/bin/python" -m pip install SCons==4.8.1
python3 "$OTP_PATCH_ROOT/tools/build_flash_boot_mock_otp.py" \
  --sdk "$SDK_ROOT" --scons-python "$OTP_BUILD_DIR/venv/bin/python" \
  --otp-fixture both --output "$OTP_BUILD_DIR"
```

3.usage

(1) 实体 OTP。按 `formal/size.json` 配置镜像，将 `formal/v2-sram.bin` 放入 OTP 补丁区，应用写入 Flash 后启动。板上已有匹配的 OTP 补丁时，只需更新 Flash 应用。

(2) 模拟 OTP。将 `flash/no3-flash-test.bin`（空白）或 `flash-seeded/no3-flash-test.bin`（预置）写入 Flash 后复位。串口操作见 [NO3 README](otp_main_only_full_test_uart_NO3/README.md)。
