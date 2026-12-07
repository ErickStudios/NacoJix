#include "interface.h"
#include <stdint.h>

#define UART0_BASE 0x10000000

#define UART0 ((volatile uint8_t *)UART0_BASE)

void tty_install(void) {
    UART0[1] = 0x00;
    UART0[3] = 0x80;

    UART0[0] = 0x03;
    UART0[1] = 0x00;

    UART0[3] = 0x03;
    UART0[2] = 0xC7;
    UART0[4] = 0x0B;
}

char tty_read_ascii(void) {
    if (!(UART0[5] & 0x01))
        return 0;

    return (char)UART0[0];
}