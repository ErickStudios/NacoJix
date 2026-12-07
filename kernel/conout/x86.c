#include "interface.h"

typedef unsigned int u32;
typedef unsigned short u16;
static volatile u32 tty_row;
static volatile u32 tty_col;
static volatile u16* const VGA = (volatile u16*)0xB8000;

static void tty_lineskip() {
    tty_row++;
    tty_col = 0;
}
void uart_putc(char c) {
    if (tty_col >= 80)
        tty_lineskip();

    if (c == '\n') tty_lineskip();
    else { 
        VGA[(tty_row * 80) + tty_col] = (u16)(0x0200 | (unsigned char)c);
        tty_col++;
    }
}

void uart_print(const char* str)
{
    while (*str)
    {
        uart_putc(*str++);
    }
}

void uart_install() {
    tty_row = 0;
    tty_col = 0;
}