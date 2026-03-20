// kernel_alloc.h - Interface for kernel memory allocator
#ifndef KERNEL_ALLOC_H
#define KERNEL_ALLOC_H

#include <stddef.h>

void *kernel_malloc(size_t size);
void kernel_free(void *ptr);
void kernel_heap_init(void);

#endif // KERNEL_ALLOC_H
