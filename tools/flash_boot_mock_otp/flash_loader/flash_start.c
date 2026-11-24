#include <stddef.h>
#include <stdint.h>

#define UART1_TBR (*(volatile uint32_t *)0x400a1004u)
#define UART1_LCR (*(volatile uint32_t *)0x400a100cu)
#define UART1_SR  (*(volatile uint32_t *)0x400a1020u)
#define UART_RX_ENABLE (1u << 5)
#define UART_TX_IDLE   (1u << 6)
#define UART_TX_ROOM   (1u << 9)

struct boot_segment {
    const uint8_t *data;
    uintptr_t destination;
    uint32_t length;
    uint32_t crc;
};

#include "flash_payload.h"

extern uint32_t rom_crc32(const void *data, uint32_t length);
extern void *rom_copy(void *destination, const void *source, size_t length);

static void boot_message(const char *message)
{
    for (; *message; message++) {
        uint32_t polls = 1000000;

        while (!(UART1_SR & UART_TX_ROOM))
            if (--polls == 0)
                return;
        UART1_TBR = (uint8_t)*message;
    }
}

__attribute__((section(".text.entry"), noreturn))
void flash_entry(void)
{
    /* The reference ROM already configured the console before handoff. */
    for (uint32_t polls = 1000000; polls && !(UART1_SR & UART_TX_IDLE); polls--) {}
    UART1_LCR |= UART_RX_ENABLE;

    for (size_t i = 0; i < sizeof(segments) / sizeof(segments[0]); i++) {
        const struct boot_segment *segment = &segments[i];
        void *destination = (void *)segment->destination;

        rom_copy(destination, segment->data, segment->length);
        if (rom_crc32(destination, segment->length) != segment->crc) {
            boot_message("NO3 FLASH COPY CRC ERROR\r\n");
            for (;;) {}
        }
    }

    __asm__ volatile ("fence.i" ::: "memory");
    boot_message("NO3 FLASH LOAD OK\r\n");
    ((void (*)(void))FLASH_SUPPORT_ENTRY)();
    for (;;) {}
}
