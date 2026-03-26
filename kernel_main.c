// kernel_main.c - Kernel allocator test helpers for Ubiquitous-OS
// kernel_main() is defined in kernel.c

#include "kernel_alloc.h"
#include <stdint.h>

// Example: run allocator smoke test (called from kernel.c if desired)
void kernel_alloc_demo(void) {
    void *mem = kernel_malloc(64);
    (void)mem;
}
