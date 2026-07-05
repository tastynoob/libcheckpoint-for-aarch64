#include "a64_restorer.h"

#include <stdint.h>

#ifndef UART_BASE
#define UART_BASE 0x09000000
#endif

#ifndef UART_CLOCK
#define UART_CLOCK 24000000
#endif

#ifndef UART_BAUD
#define UART_BAUD 115200
#endif

#define PL011_DR    0x000
#define PL011_FR    0x018
#define PL011_IBRD  0x024
#define PL011_FBRD  0x028
#define PL011_LCRH  0x02c
#define PL011_CR    0x030
#define PL011_IMSC  0x038
#define PL011_ICR   0x044

#define PL011_FR_TXFF     (1U << 5)
#define PL011_LCRH_FEN    (1U << 4)
#define PL011_LCRH_WLEN_8 (3U << 5)
#define PL011_CR_UARTEN   (1U << 0)
#define PL011_CR_TXE      (1U << 8)
#define PL011_CR_RXE      (1U << 9)

static volatile uint32_t *const uart = (volatile uint32_t *)(uintptr_t)UART_BASE;

static void pl011_write(uint32_t offset, uint32_t value)
{
    uart[offset / sizeof(uint32_t)] = value;
}

static uint32_t pl011_read(uint32_t offset)
{
    return uart[offset / sizeof(uint32_t)];
}

void a64_uart_init(void)
{
    const uint32_t denom = 16U * (uint32_t)UART_BAUD;
    const uint32_t integer = (uint32_t)UART_CLOCK / denom;
    const uint32_t rem = (uint32_t)UART_CLOCK % denom;
    const uint32_t fraction = ((rem * 64U) + (denom / 2U)) / denom;

    pl011_write(PL011_CR, 0);
    pl011_write(PL011_ICR, 0x7ff);
    pl011_write(PL011_IMSC, 0);
    pl011_write(PL011_IBRD, integer);
    pl011_write(PL011_FBRD, fraction);
    pl011_write(PL011_LCRH, PL011_LCRH_WLEN_8 | PL011_LCRH_FEN);
    pl011_write(PL011_CR, PL011_CR_UARTEN | PL011_CR_TXE | PL011_CR_RXE);
}

void a64_uart_putc(char c)
{
    if (c == '\n') {
        a64_uart_putc('\r');
    }

    while ((pl011_read(PL011_FR) & PL011_FR_TXFF) != 0) {
    }
    pl011_write(PL011_DR, (uint32_t)c);
}

void a64_uart_puts(const char *s)
{
    while (*s != '\0') {
        a64_uart_putc(*s++);
    }
}

void a64_uart_put_hex(uint64_t value)
{
    static const char digits[] = "0123456789abcdef";

    a64_uart_puts("0x");
    for (int shift = 60; shift >= 0; shift -= 4) {
        a64_uart_putc(digits[(value >> (uint64_t)shift) & 0xfU]);
    }
}
