/* Minimal Raspberry Pi 3 Kernel Linker Script */
ENTRY(_start)
SECTIONS {
    . = 0x80000;
    .text : {
        *(.text.boot)
        *(.text*)
    }
    .rodata : { *(.rodata*) }
    .data : { *(.data*) }
    .bss : {
        __bss_start = .;
        *(.bss*)
        __bss_end = .;
    }
    . = 0x90000;
    __heap_start = .;
    . = . + 0x20000; /* 128 KB heap */
    __heap_end = .;
    . = ALIGN(8);
    _stack_top = 0xC0000; /* 64 KB above heap end at 0xB0000 */
}
