#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define DISPLAY_WIDTH  128
#define DISPLAY_HEIGHT 64

// Button IDs
#define BTN_A      0
#define BTN_B      1
#define BTN_LEFT   2
#define BTN_RIGHT  3
#define BTN_COUNT  4

// Display: one byte per pixel (0=off, 1=on), row-major, WIDTH*HEIGHT bytes
void platform_display_init(void);
void platform_display_flush(const uint8_t *framebuf);

// Input
bool platform_button_pressed(int btn);

// Audio
void platform_audio_beep(int freq_hz, int duration_ms);

// Persistent storage: save/load a fixed-size blob
void platform_storage_save(const void *data, size_t len);
bool platform_storage_load(void *data, size_t len);

// Timing
uint32_t platform_time_ms(void);
void platform_delay_ms(uint32_t ms);

// Event pump (SDL needs this; on ESP32 this is a no-op)
void platform_poll_events(void);
bool platform_should_quit(void);
