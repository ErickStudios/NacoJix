#ifndef UART_GENERAL_H
#define UART_GENERAL_H

// RISC-V 32 Section
#define UART_BASE 0x10000000UL
#define UART_THR (*(volatile unsigned char*)(UART_BASE + 0))
#define UART_LSR (*(volatile unsigned char*)(UART_BASE + 5))

#endif