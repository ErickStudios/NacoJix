
#include "../include/jix.h"
#include "../include/arch.h"
#include "../include/uart_gene.h"

#include "conout/interface.h"
#include "tty/interface.h"
#include "stdint.h"

#define JIX_MAGIC UINT32_C(0x91C5E41C)

ArchDescriptor* globalIdentifiedArch;

void JixMemoryInstall();

void jix_main(uint32_t magic, ArchDescriptor* jixInfo)
{
    globalIdentifiedArch = jixInfo;
    
    tty_install();
    uart_install();
    JixMemoryInstall();
    uart_print("JIX kernel MultiArch Loader...\n");

    if ((uint32_t)magic != JIX_MAGIC)
    {
        uart_print("[JIX] Invalid bootloader!\n");
        return;
    }
    uart_print("[JIX] Valid bootloader ok.\n");

    METATABLE* TestTable = JixTable();
    if (!TestTable) {
        uart_print("[JIX] Cannot initialize Object Manager.\n");
        return;
    }
    uart_print("[JIX] Object Manager initialized ok.\n");

    METATABLE* MyTable = JixTable();

    SetProperty(MyTable, "MyName", META_POINTER, (METATHING){
        .pointer = "Hello World"
    });

    METAENTRY* name = GetProperty(MyTable, "MyName");

    if (name)
        uart_print((const char*)name->anyThing.pointer);

    while (1) {
        char c = tty_read_ascii();
        if (c) {
            uart_putc(c);
        }
    }
}
