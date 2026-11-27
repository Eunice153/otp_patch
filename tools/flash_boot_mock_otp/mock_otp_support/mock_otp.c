#include "ls_hal_otp_ctrl.h"
#include <string.h>

extern void *mock_rom_memcpy(void *, const void *, size_t);
extern void *mock_rom_memset(void *, int, size_t);

/* 此编译单元持有模拟 OTP 的预置数据。 */
#define MOCK_OTP_STORAGE_FIXTURE
#include "fixture_values.h"

#define OTP_RECORD_START 0x280u
#define OTP_RECORD_END   0x300u

/* Zero here represents an erased 0xff. */
static __attribute__((section(".bss.mock_storage"))) uint8_t programmed_bits[OTP_RECORD_END - OTP_RECORD_START];

/**
 * @brief 每次启动时恢复预置记录，或将 SRAM 模拟 OTP 恢复为空白状态。
 */
void mock_otp_reset(void)
{
#ifdef MOCK_OTP_SEEDED
	mock_rom_memcpy(programmed_bits, persistent_fixture, sizeof(programmed_bits));
#else
	mock_rom_memset(programmed_bits, 0, sizeof(programmed_bits));
#endif
}

/**
 * @brief 检查读写请求是否完整落在模拟口令及密钥记录区内。
 * @param offset 起始 OTP 偏移。
 * @param data 读写缓冲区。
 * @param length 读写的字节数。
 * @return 缓冲区有效、长度非零且整个范围在 0x280 到 0x2FF 内时返回 true。
 */
static bool valid_range(uint32_t offset, const uint8_t *data, uint32_t length)
{
	return data && length && offset >= OTP_RECORD_START &&
	       offset < OTP_RECORD_END && length <= OTP_RECORD_END - offset;
}

/**
 * @brief 读取预置的 UID 或批次号，或从 SRAM 还原模拟 OTP 记录。
 * @param offset OTP 起始偏移。
 * @param data 输出缓冲区，至少有 length 字节。
 * @param length 读取长度，UID 和批次号固定为 8 字节。
 * @retval HAL_OK 已读取数据，受保护的字节返回 0xFF。
 * @retval HAL_INVALIAD_PARAM 指针、长度或偏移无效。
 */
HAL_StatusTypeDef HAL_OTP_Read(uint32_t offset, uint8_t *data, uint32_t length)
{
	if (data && length == 8 && (offset == 0 || offset == 0x170)) {
		/* 只在调用方的有效缓冲区内填充被读保护屏蔽的字节。 */
		if (v2_otp_read_is_masked(offset & ~31u, 32))
			mock_rom_memset(data, 0xff, length);
		else
			mock_rom_memcpy(data, offset == 0x170 ? test_uid : test_lot, length);
		return HAL_OK;
	}
	if (!valid_range(offset, data, length))
		return HAL_INVALIAD_PARAM;

	for (uint32_t i = 0; i < length; i++) {
		uint32_t address = offset + i;

		data[i] = v2_otp_read_is_masked(address & ~31u, 32) ?
			  0xff : (uint8_t)~programmed_bits[address - OTP_RECORD_START];
	}

	return HAL_OK;
}

/**
 * @brief 检查整段请求是否符合 OTP 的 1 到 0 单向写入规则，再更新 SRAM 模拟区。
 * @param offset OTP 起始偏移。
 * @param data 待写入的记录数据。
 * @param length 写入的字节数。
 * @retval HAL_OK 已更新模拟记录。
 * @retval HAL_INVALIAD_PARAM 指针、长度或偏移无效。
 * @retval HAL_ERROR 请求需要把已清零的位恢复为 1。
 */
HAL_StatusTypeDef HAL_OTP_Write(uint32_t offset, uint8_t *data, uint32_t length)
{
	if (!valid_range(offset, data, length))
		return HAL_INVALIAD_PARAM;

	offset -= OTP_RECORD_START;
	/* Check the entire request before modifying any byte. */
	for (uint32_t i = 0; i < length; i++)
		if (programmed_bits[offset + i] & data[i])
			return HAL_ERROR;

	for (uint32_t i = 0; i < length; i++)
		programmed_bits[offset + i] |= (uint8_t)~data[i];

	return HAL_OK;
}
