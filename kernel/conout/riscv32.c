#include "interface.h"

typedef unsigned char u8;
typedef unsigned int usize;

#define UART_BASE 0x10000000U

#define UART_THR (*(volatile u8*)(UART_BASE + 0))
#define UART_LSR (*(volatile u8*)(UART_BASE + 5))

void uart_putc(char c)
{
    while (!(UART_LSR & 0x20));

    UART_THR = (u8)c;
}

void uart_print(const char* str)
{
    while (*str)
        uart_putc(*str++);
}

void uart_install(void)
{
}