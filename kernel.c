/*
 * Minimal Raspberry Pi 3 Kernel C Entry Point
 * Compatible with bootloader and bump allocator
 */
#include <stddef.h>
#include "kernel_alloc.h"
#include "storage.h"

// Stubs for device routines
#include "keyboard.h"
typedef unsigned int u32;
// Storage routines now in storage.c
// Simple HDMI framebuffer console for Raspberry Pi 3 (Ubiquitous-OS)
// Minimal implementation: 80x25 text, 8x16 font, no scrolling, no color
// Only ASCII, no VT100, no program execution
#include <stdint.h>
#define FB_BASE 0x3F000000UL
#define FB_WIDTH 640
#define FB_HEIGHT 480
#define CHAR_WIDTH 8
#define CHAR_HEIGHT 16
#define CON_COLS (FB_WIDTH/CHAR_WIDTH)
#define CON_ROWS (FB_HEIGHT/CHAR_HEIGHT)
static volatile uint32_t *fb = (volatile uint32_t *)(FB_BASE + 0x100000); // Example address
static int cursor_x = 0, cursor_y = 0;
#include "font8x16.c"
void hdmi_console_init(void) {
    // In real code, mailbox setup for framebuffer would go here
    // For demo, assume fb points to valid 640x480x32bpp buffer
    cursor_x = 0; cursor_y = 0;
    for (int y = 0; y < FB_HEIGHT; ++y)
        for (int x = 0; x < FB_WIDTH; ++x)
            fb[y * FB_WIDTH + x] = 0x000000; // Black
}
static void draw_char(int x, int y, char c) {
    for (int row = 0; row < CHAR_HEIGHT; ++row) {
        uint8_t bits = font8x16[(uint8_t)c][row];
        for (int col = 0; col < CHAR_WIDTH; ++col) {
            uint32_t color = (bits & (1 << (7-col))) ? 0xFFFFFF : 0x000000;
            fb[(y*CHAR_HEIGHT+row)*FB_WIDTH + (x*CHAR_WIDTH+col)] = color;
        }
    }
}
void hdmi_console_putc(char c) {
    if (c == '\n') { cursor_x = 0; if (++cursor_y >= CON_ROWS) cursor_y = 0; return; }
    draw_char(cursor_x, cursor_y, c);
    if (++cursor_x >= CON_COLS) { cursor_x = 0; if (++cursor_y >= CON_ROWS) cursor_y = 0; }
}
void hdmi_console_puts(const char *s) { while (*s) hdmi_console_putc(*s++); }

void kernel_main(void) {
    // Initialize heap allocator
    kernel_heap_init();
    // Initialize device stubs
    storage_init();
    keyboard_init();
    keyboard_gpio_init();
    hdmi_console_init();
    // Print stub message
    hdmi_console_puts("Minimal kernel booted.\n");
    // Example: poll GPIO keypad and print key
    while (1) {
        int key = keyboard_gpio_read();
        if (key != -1) {
            hdmi_console_putc((char)key);
        }
    }
}
