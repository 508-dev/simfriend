#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t        width;
    uint8_t        height;
    const uint8_t *data;   // packed 1-bit per pixel, row-major, MSB=leftmost
} Sprite;

void render_init(void);
void render_clear(void);
void render_pixel(int x, int y, bool on);
void render_rect(int x, int y, int w, int h, bool filled);
void render_hline(int x, int y, int len);
void render_sprite(int x, int y, const Sprite *spr);
void render_number(int x, int y, int n);    // draws up to 3 digits
void render_flush(void);                    // calls platform_display_flush
