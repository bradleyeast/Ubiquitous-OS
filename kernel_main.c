// kernel_main.c - Kernel entry point for Ubiquitous-OS (Raspberry Pi 3)
// Calls kernel_heap_init and demonstrates allocation

#include "kernel_alloc.h"
#include <stdint.h>

void kernel_main(void) {
    kernel_heap_init();
    // Example allocation
    void *mem = kernel_malloc(64);
    (void)mem;
    
    // Keyboard input demo
    extern void keyboard_init(void);
    extern char keyboard_poll(void);
    keyboard_init();
    while (1) {
        char c = keyboard_poll();
        if (c) {
            // Handle keypress (e.g., print to screen, buffer, etc.)
        }
    }
}
