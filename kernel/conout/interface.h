#ifndef _CONOUT_JIX_INTERFACE_
#define _CONOUT_JIX_INTERFACE_

void uart_putc(char c);
void uart_print(const char* str);
void uart_install();

#endif // !_CONOUT_JIX_INTERFACE_