// kernel_alloc.c - Basic bump allocator for Ubiquitous-OS kernel (Raspberry Pi 3)
// Provides kernel_malloc and kernel_free (free is a no-op for bump allocator)

#include <stddef.h>
#include <stdint.h>

#define KERNEL_HEAP_START 0x90000UL
#define KERNEL_HEAP_SIZE  (128 * 1024) // 128 KB heap

static uint8_t *heap_ptr = (uint8_t *)KERNEL_HEAP_START;
static uint8_t *heap_end = (uint8_t *)(KERNEL_HEAP_START + KERNEL_HEAP_SIZE);

void *kernel_malloc(size_t size) {
    // Align to 8 bytes
    size = (size + 7) & ~7UL;
    if (heap_ptr + size > heap_end) {
        return NULL; // Out of memory
    }
    void *ptr = heap_ptr;
    heap_ptr += size;
    return ptr;
}

void kernel_free(void *ptr) {
    // No-op for bump allocator
    (void)ptr;
}

void kernel_heap_init(void) {
    heap_ptr = (uint8_t *)KERNEL_HEAP_START;
}
