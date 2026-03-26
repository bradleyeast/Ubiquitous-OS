// keyboard_gpio.c - Simple polling-based GPIO matrix keypad input for Raspberry Pi 3 (Ubiquitous-OS)
// This example assumes a 4x4 matrix keypad connected to GPIO pins.
// For USB keyboards, a full USB stack is required, which is non-trivial for bare-metal.
// This code demonstrates GPIO polling for a basic keypad as a proof of concept.

#include <stdint.h>
#include <stddef.h>

#define GPIO_BASE 0x3F200000UL
#define GPFSEL0   (*(volatile uint32_t *)(GPIO_BASE + 0x00))
#define GPFSEL1   (*(volatile uint32_t *)(GPIO_BASE + 0x04))
#define GPFSEL2   (*(volatile uint32_t *)(GPIO_BASE + 0x08))
#define GPSET0    (*(volatile uint32_t *)(GPIO_BASE + 0x1C))
#define GPCLR0    (*(volatile uint32_t *)(GPIO_BASE + 0x28))
#define GPLEV0    (*(volatile uint32_t *)(GPIO_BASE + 0x34))

// Example: 4 rows (GPIO 17-20), 4 cols (GPIO 21-24)
#define ROWS 4
#define COLS 4
static const int row_pins[ROWS] = {17, 18, 19, 20};
static const int col_pins[COLS] = {21, 22, 23, 24};

// Keymap for 4x4 keypad
static const char keymap[ROWS][COLS] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

static void gpio_set_input(int pin) {
    volatile uint32_t *gpfsel;
    if (pin < 10)      gpfsel = &GPFSEL0;
    else if (pin < 20) gpfsel = &GPFSEL1;
    else               gpfsel = &GPFSEL2;
    int shift = (pin % 10) * 3;
    *gpfsel &= ~(7 << shift); // Set as input (000)
}

static void gpio_set_output(int pin) {
    volatile uint32_t *gpfsel;
    if (pin < 10)      gpfsel = &GPFSEL0;
    else if (pin < 20) gpfsel = &GPFSEL1;
    else               gpfsel = &GPFSEL2;
    int shift = (pin % 10) * 3;
    *gpfsel = (*gpfsel & ~(7 << shift)) | (1 << shift); // Set as output (001)
}

static void gpio_write(int pin, int value) {
    if (value)
        GPSET0 = (1 << pin);
    else
        GPCLR0 = (1 << pin);
}

static int gpio_read(int pin) {
    return (GPLEV0 & (1 << pin)) ? 1 : 0;
}

void keyboard_gpio_init(void) {
    // Set row pins as outputs, col pins as inputs
    for (int i = 0; i < ROWS; ++i) gpio_set_output(row_pins[i]);
    for (int j = 0; j < COLS; ++j) gpio_set_input(col_pins[j]);
}

// Returns ASCII code of key pressed, or -1 if none
int keyboard_gpio_read(void) {
    for (int i = 0; i < ROWS; ++i) {
        // Set all rows high
        for (int r = 0; r < ROWS; ++r) gpio_write(row_pins[r], 1);
        // Set current row low
        gpio_write(row_pins[i], 0);
        // Scan columns
        for (int j = 0; j < COLS; ++j) {
            if (!gpio_read(col_pins[j])) { // Active low
                // Debounce: wait for release
                while (!gpio_read(col_pins[j]));
                return keymap[i][j];
            }
        }
    }
    return -1;
}
