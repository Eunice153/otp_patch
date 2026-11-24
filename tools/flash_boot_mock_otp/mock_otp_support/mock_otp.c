#include "ls_hal_otp_ctrl.h"
#include <string.h>

extern void *mock_rom_memcpy(void *, const void *, size_t);
extern void *mock_rom_memset(void *, int, size_t);

#include "fixture_values.h"

#define OTP_RECORD_START 0x280u
#define OTP_RECORD_END   0x300u

/* Zero here represents an erased 0xff. */
static __attribute__((section(".bss.mock_storage"))) uint8_t programmed_bits[OTP_RECORD_END - OTP_RECORD_START];

void mock_otp_reset(void)
{
#ifdef MOCK_OTP_SEEDED
	mock_rom_memcpy(programmed_bits, persistent_fixture, sizeof(programmed_bits));
#else
	mock_rom_memset(programmed_bits, 0, sizeof(programmed_bits));
#endif
}

static bool valid_range(uint32_t offset, const uint8_t *data, uint32_t length)
{
	return data && length && offset >= OTP_RECORD_START &&
	       offset < OTP_RECORD_END && length <= OTP_RECORD_END - offset;
}

HAL_StatusTypeDef HAL_OTP_Read(uint32_t offset, uint8_t *data, uint32_t length)
{
	if (data && length == 8 && (offset == 0 || offset == 0x170)) {
		mock_rom_memcpy(data, offset == 0x170 ? test_uid : test_lot, length);
		return HAL_OK;
	}
	if (!valid_range(offset, data, length))
		return HAL_INVALIAD_PARAM;

	offset -= OTP_RECORD_START;
	for (uint32_t i = 0; i < length; i++)
		data[i] = (uint8_t)~programmed_bits[offset + i];

	return HAL_OK;
}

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
