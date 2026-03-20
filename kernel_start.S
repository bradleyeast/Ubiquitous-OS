// Minimal ARMv8 startup for Raspberry Pi 3
// Sets up stack, clears BSS, jumps to kernel_main
    .section .text.boot
    .global _start
_start:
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
    bl kernel_main
    b .
