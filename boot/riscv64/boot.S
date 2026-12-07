
.section .text.init
.globl _start

.set JIX_MAGIC, 0x91C5E41C

_start:
    # Only boot hart 0
    bnez a0, .Lpark

    # Configure stack
    la sp, _stack_top
    andi sp, sp, -16

    # Save boot information
    la t0, __strap
    sd a0, 8(t0)       # Hart ID
    sd a1, 16(t0)      # Device Tree Pointer

    # Prepare JIX entry arguments
    li a0, JIX_MAGIC
    addiw a0, a0, 0
    la a1, __strap

    call jix_main

.Lpark:
    wfi
    j .Lpark


.section .data
.align 3

__strap:
    .dword 0x415CB      # Architecture ID
    .dword 0            # Hart ID
    .dword 0            # Hart Pointer / FDT


.section .bss
.align 12

stack:
    .space 16384

.globl _stack_top
_stack_top:
