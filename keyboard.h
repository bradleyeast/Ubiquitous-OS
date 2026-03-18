// keyboard.h - Keyboard input interface for Raspberry Pi 3 (bare-metal)
#ifndef KEYBOARD_H
#define KEYBOARD_H

// USB keyboard (stub)
void keyboard_init(void);
char keyboard_poll(void);

// GPIO matrix keypad
void keyboard_gpio_init(void);
int keyboard_gpio_read(void);

#endif // KEYBOARD_H
