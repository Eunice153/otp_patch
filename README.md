# otp_patch prj

1.git clone project with name otp_patch
cd ls_sdk
git clone http://github.com/Eunice/otp_patch.git otp_patch

2.build
# otp_sample
otp_patch/otp_main_only$ scons ic=qsh
# otp driver
# 生成 otp_patch.elf文件
otp_patch/otp_patch_driver$ riscv64-unknown-elf-gcc -o otp_patch.elf  -std=c11 -mabi=ilp32f -march=rv32imafc_zifencei_xtheade -mshorten-memrefs -mstrict-align -msave-restore -malign-data=natural -g -ffunction-sections -fdata-sections -fstrict-volatile-bitfields -fno-common -Wall -Os -nostdlib -T otp_patch.ld -T rom_sym.ld -DQSH -DGLOBAL_OUTPUT_LVL=0 -DNDEBUG -I. -I/home/eunice/zephyr_workspace/ls_sdk/bootloader/boot_ram/qsh -I/home/eunice/zephyr_workspace/ls_sdk/hal_driver/inc -I/home/eunice/zephyr_workspace/ls_sdk/hal_driver/api -I/home/eunice/zephyr_workspace/ls_sdk/hal_driver/api/otbn -I/home/eunice/zephyr_workspace/ls_sdk/module/common -I/home/eunice/zephyr_workspace/ls_sdk/module/crc -I/home/eunice/zephyr_workspace/ls_sdk/module/debug -I/home/eunice/zephyr_workspace/ls_sdk/module/debug/mini-printf -I/home/eunice/zephyr_workspace/ls_sdk/module/debug/RTT -I/home/eunice/zephyr_workspace/ls_sdk/module/debug/semihosting/riscv -I/home/eunice/zephyr_workspace/ls_sdk/module/static_buffer -I/home/eunice/zephyr_workspace/ls_sdk/module/micro-ecc -I/home/eunice/zephyr_workspace/ls_sdk/soc -I/home/eunice/zephyr_workspace/ls_sdk/soc/rv32 -I/home/eunice/zephyr_workspace/ls_sdk/soc/rv32/qsh -I/home/eunice/zephyr_workspace/ls_sdk/soc/rv32/qsh/include otp_patch.c
# 生成otp_patch.asm
otp_patch/otp_patch_driver$ riscv64-unknown-elf-objdump -d -x -z otp_patch.elf >otp_patch.asm
# 生成 otp_patch.bin
otp_patch/otp_patch_driver$ riscv64-unknown-elf-objcopy -O binary otp_patch.elf otp_patch.bin

3.usage
(1) 板上配置好与应用入口地址匹配的 OTP 补丁后，将 otp_sample 应用烧录到 Flash 运行。
(2) 板上已有匹配的 OTP 补丁时，只需更新 Flash 中的应用。
