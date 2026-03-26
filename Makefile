CROSS   = aarch64-none-elf
CFLAGS  = -ffreestanding -O2 -nostdlib -nostartfiles -Wall -Wextra -I.
LDFLAGS = -T kernel.ld -nostdlib

OBJS = kernel_start.o kernel.o kernel_alloc.o storage.o keyboard.o \
       keyboard_gpio.o kernel_main.o

all: kernel8.img

kernel_start.o: kernel_start.S
	$(CROSS)-gcc -c $< -o $@

kernel.o: kernel.c font8x16.c
	$(CROSS)-gcc $(CFLAGS) -c kernel.c -o $@

kernel_alloc.o: kernel_alloc.c kernel_alloc.h
	$(CROSS)-gcc $(CFLAGS) -c $< -o $@

storage.o: storage.c storage.h
	$(CROSS)-gcc $(CFLAGS) -c $< -o $@

keyboard.o: keyboard.c keyboard.h
	$(CROSS)-gcc $(CFLAGS) -c $< -o $@

keyboard_gpio.o: keyboard_gpio.c
	$(CROSS)-gcc $(CFLAGS) -c $< -o $@

kernel_main.o: kernel_main.c kernel_alloc.h
	$(CROSS)-gcc $(CFLAGS) -c $< -o $@

kernel8.img: $(OBJS) kernel.ld
	$(CROSS)-ld $(LDFLAGS) $(OBJS) -o $@

clean:
	rm -f *.o *.img
