.section .text.init
.globl _start
.type _start, @function

.set JIX_MAGIC, 0x91C5E41C

_start:
    # Only boot hart 0
    bnez a0, .Lpark

    # Configure Stack
    la sp, _stack_top
    andi sp, sp, -16

    # Save boot information
    la t0, __strap

    sw a0, 4(t0)
    sw a1, 8(t0)

    # Prepare JIX arguments
    li a0, JIX_MAGIC
    la a1, __strap

    call jix_main

.Lpark:
    wfi
    j .Lpark


.section .data
.align 2

__strap:
    .word 0x415CB
    .word 0
    .word 0


.section .bss
.align 12

stack:
    .space 16384

.globl _stack_top
_stack_top: