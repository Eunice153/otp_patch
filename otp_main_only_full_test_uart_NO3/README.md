# NO3 串口测试应用

1.build

构建命令见 [仓库 README](../README.md)。单独构建 NO3 时，可用 `sdk_root` 参数或 `SDK_ROOT` 环境变量指定 SDK。

2.usage

UART1，PN04（TX）、PN03（RX），115200、8N1。

串口脚本见 [test_tools](test_tools/) 和 [仓库 test_tools](../test_tools/)。SM2、SM4 导入脚本用 `--password` 传入口令。帧格式见 [NO3 串口测试命令](../test_file/NO3串口测试命令.md)。
