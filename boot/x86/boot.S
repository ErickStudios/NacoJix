
.section .multiboot, "a", @progbits
.align 4

.set MB_MAGIC, 0x1BADB002
.set MB_MAGICC, 0x2BADB002
.set MB_FLAGS, 0x00000003
.set MB_CHECKSUM, -(MB_MAGIC + MB_FLAGS)
.set JIX_MAGIC, 0x91C5E41C

.long MB_MAGIC
.long MB_FLAGS
.long MB_CHECKSUM

.section .text
.global _start
.extern jix_main

_start:
    cli
    cmp $MB_MAGICC, %eax # compare with magic
    jz .startInitialization # start initialization
    hlt # halt cpu

.startInitialization:
    mov $stack_top, %esp
    mov $JIX_MAGIC, %eax # load jix firm
    push %eax
    call jix_main

    add $4, %esp

halt:
    cli
    hlt
    jmp halt

.section .bss
.align 16

stack_bottom:
    .skip 16384
stack_top:
