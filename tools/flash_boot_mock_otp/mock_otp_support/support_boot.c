#include <stddef.h>
#include <stdint.h>
#include "proof_values.h"
extern uint32_t rom_crc32(const void *, uint32_t);
extern void *mock_rom_memset(void *, int, size_t);
static void message(const char *s)
{
    volatile uint32_t *tx = (volatile uint32_t *)0x400A1004;
    volatile uint32_t *status = (volatile uint32_t *)0x400A1020;
    for (; *s; ++s) {
        unsigned limit = 0xF4240;
        while (!(*status & (1u << 9)))
            if (--limit == 0)
                return;
        *tx = (uint8_t)*s;
    }
}
void erase_expand_area(void)
{
    mock_rom_memset((void *)0x1011C000, 0xA5, 0x4000);
    message("V2 SRAM DESTINATION CLEARED\r\n");
}
void check_expand_area(void)
{
    if (rom_crc32((const void *)0x1011C000, V2_EXPANDED_LENGTH) != V2_EXPANDED_CRC) {
        message("V2 EXPANDED CRC ERROR\r\n");
        for (;;) {}
    }
    message("V2 SELF DECOMPRESS OK\r\n");
}

/* ROM starts a boot watchdog on this board. The Flash test ends its ownership
 * here in M mode, so V2 can arm IWDT1 for each service independently. */
void test_release_boot_watchdog(void)
{
    *(volatile uint32_t *)0x400A1804 = 0;
}

void test_report_cycle_access(void)
{
    uint32_t counter_enable;

    __asm__ volatile ("csrr %0, mcounteren" : "=r"(counter_enable));
    message((counter_enable & 1) ? "NO3 CYCLE READ ENABLED\r\n"
                                : "NO3 CYCLE READ DISABLED\r\n");
}
