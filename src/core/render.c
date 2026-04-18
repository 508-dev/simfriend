#include "render.h"
#include "../platform.h"
#include <string.h>

static uint8_t g_fb[DISPLAY_WIDTH * DISPLAY_HEIGHT];

// 5x7 font for digits 0-9, row-major, one byte per row, MSB = leftmost pixel
static const uint8_t font_digits[10][7] = {
    {0x70, 0x88, 0x88, 0x88, 0x88, 0x88, 0x70}, // 0
    {0x20, 0x60, 0x20, 0x20, 0x20, 0x20, 0x70}, // 1
    {0x70, 0x88, 0x08, 0x10, 0x20, 0x40, 0xF8}, // 2
    {0x70, 0x88, 0x08, 0x30, 0x08, 0x88, 0x70}, // 3
    {0x10, 0x30, 0x50, 0x90, 0xF8, 0x10, 0x10}, // 4
    {0xF8, 0x80, 0xF0, 0x08, 0x08, 0x88, 0x70}, // 5
    {0x38, 0x40, 0x80, 0xF0, 0x88, 0x88, 0x70}, // 6
    {0xF8, 0x08, 0x10, 0x20, 0x20, 0x20, 0x20}, // 7
    {0x70, 0x88, 0x88, 0x70, 0x88, 0x88, 0x70}, // 8
    {0x70, 0x88, 0x88, 0x78, 0x08, 0x10, 0x60}, // 9
};

void render_init(void) {
    memset(g_fb, 0, sizeof(g_fb));
}

void render_clear(void) {
    memset(g_fb, 0, sizeof(g_fb));
}

void render_pixel(int x, int y, bool on) {
    if (x < 0 || x >= DISPLAY_WIDTH || y < 0 || y >= DISPLAY_HEIGHT) return;
    g_fb[y * DISPLAY_WIDTH + x] = on ? 1 : 0;
}

void render_rect(int x, int y, int w, int h, bool filled) {
    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            bool edge = (row == y || row == y + h - 1 || col == x || col == x + w - 1);
            if (filled || edge)
                render_pixel(col, row, true);
        }
    }
}

void render_hline(int x, int y, int len) {
    for (int i = 0; i < len; i++) render_pixel(x + i, y, true);
}

void render_sprite(int x, int y, const Sprite *spr) {
    int bytes_per_row = (spr->width + 7) / 8;
    for (int row = 0; row < spr->height; row++) {
        for (int col = 0; col < spr->width; col++) {
            int byte_idx = row * bytes_per_row + col / 8;
            int bit      = 7 - (col % 8);
            if (spr->data[byte_idx] & (1 << bit))
                render_pixel(x + col, y + row, true);
        }
    }
}

void render_number(int x, int y, int n) {
    if (n < 0) n = 0;
    if (n > 999) n = 999;

    int digits[3], len = 0;
    if (n >= 100) digits[len++] = n / 100;
    if (n >= 10)  digits[len++] = (n % 100) / 10;
    digits[len++] = n % 10;

    for (int i = 0; i < len; i++) {
        for (int row = 0; row < 7; row++) {
            uint8_t rdata = font_digits[digits[i]][row];
            for (int col = 0; col < 5; col++) {
                if (rdata & (0x80 >> col))
                    render_pixel(x + i * 6 + col, y + row, true);
            }
        }
    }
}

void render_flush(void) {
    platform_display_flush(g_fb);
}
