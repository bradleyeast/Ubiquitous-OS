# Ubiquitous-OS: Raspberry Pi 3 Implementation Plan

## Problem Statement
Implement a basic operating system for the Raspberry Pi 3 from scratch in the Ubiquitous-OS repository. Initial features:
- Minimal bootloader
- Memory allocation
- Storage management
- Keyboard input
- Simple HDMI console UI (prints keyboard input, does not run programs)

## Approach
- Start with a minimal bootloader to initialize hardware and jump to the kernel.
- Implement a basic memory allocator for the kernel.
- Set up storage management for SD card or block device access.
- Add keyboard input support (USB or GPIO).
- Create a simple HDMI console UI that displays keyboard input.

## Todos
- Set up minimal bootloader
- Implement memory allocation
- Implement storage management
- Implement keyboard input
- Create HDMI console UI

## Dependencies
- All components depend on the bootloader.
- Console UI depends on keyboard input.

## Notes
- No existing code for these components is present in the Ubiquitous-OS repo.
- All work will be from scratch, targeting Raspberry Pi 3 hardware.
- Further planning may be needed for hardware specifics (e.g., USB stack, HDMI init).
