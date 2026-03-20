/*
 * Minimal Raspberry Pi 3 Bootloader (Ubiquitous-OS)
 *
 * - Sets up stack pointer
 * - Clears BSS
 * - Jumps to kernel_main
 *
 * ARMv8-A AArch64 Assembly (for Pi 3)
 */

    .section .text.boot
    .globl _start
    .align  7

_start:
    // Set up stack pointer (use 0x80000 as example stack top)
    ldr x0, =_stack_top
    mov sp, x0

    // Clear BSS
    ldr x1, =__bss_start
    ldr x2, =__bss_end
    mov x3, #0
1:  cmp x1, x2
    b.ge 2f
    str x3, [x1], #8
    b 1b
2:

    // Jump to kernel_main
    ldr x0, =kernel_main
    br  x0

    // Infinite loop if kernel_main returns
    b   .

    .section .bss
    .align 3
__bss_start:
    .skip 0x1000
__bss_end:

    .section .stack
    .align 3
_stack_top:
    .skip 0x4000

    .section .text
    .globl kernel_main
kernel_main:
    // Call C kernel_main (assume address is kernel_main_c)
    ldr x0, =kernel_main_c
    blr x0
    b .
