#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include <stdint.h>

void storage_init(void);
int storage_read(uint32_t lba, void *buf, uint32_t count);
int storage_write(uint32_t lba, const void *buf, uint32_t count);

#endif // STORAGE_H
