#include "game.h"
#include "pet.h"
#include "render.h"
#include "../platform.h"
#include <stdbool.h>

// Simple placeholder 16x16 pet sprite (egg shape)
static const uint8_t sprite_egg_data[] = {
    0x07, 0xE0,  // row 0:  00000111 11100000
    0x1F, 0xF8,  // row 1:  00011111 11111000
    0x3F, 0xFC,  // row 2
    0x7F, 0xFE,  // row 3
    0xFF, 0xFF,  // row 4
    0xFF, 0xFF,  // row 5
    0xFF, 0xFF,  // row 6
    0xFF, 0xFF,  // row 7
    0xFF, 0xFF,  // row 8
    0xFF, 0xFF,  // row 9
    0xFF, 0xFF,  // row 10
    0x7F, 0xFE,  // row 11
    0x3F, 0xFC,  // row 12
    0x1F, 0xF8,  // row 13
    0x07, 0xE0,  // row 14
    0x00, 0x00,  // row 15
};
static const Sprite sprite_egg = { 16, 16, sprite_egg_data };

typedef enum {
    SCREEN_PET,
    SCREEN_MENU,
    SCREEN_STATUS,
} Screen;

typedef enum {
    MENU_FEED = 0,
    MENU_PLAY,
    MENU_MED,
    MENU_SLEEP,
    MENU_COUNT,
} MenuItem;

// Menu item labels — used when text rendering is added
static const char * const menu_labels[MENU_COUNT] __attribute__((unused)) = {
    "FEED", "PLAY", "MED", "ZZZ"
};

static PetState  g_pet;
static Screen    g_screen   = SCREEN_PET;
static MenuItem  g_menu_sel = MENU_FEED;
static uint32_t  g_last_pet_tick;
static uint32_t  g_last_save;
static bool      g_btn_prev[BTN_COUNT];

static bool btn_just_pressed(int btn) {
    bool now = platform_button_pressed(btn);
    bool prev = g_btn_prev[btn];
    g_btn_prev[btn] = now;
    return now && !prev;
}

static void draw_status_bar(void) {
    // Hunger bar (top-left)
    render_rect(2, 2, 30, 5, false);
    int hunger_fill = (g_pet.hunger * 28) / 100;
    render_rect(3, 3, hunger_fill, 3, true);

    // Happiness bar
    render_rect(2, 9, 30, 5, false);
    int happy_fill = (g_pet.happiness * 28) / 100;
    render_rect(3, 10, happy_fill, 3, true);

    // Health bar
    render_rect(2, 16, 30, 5, false);
    int health_fill = (g_pet.health * 28) / 100;
    render_rect(3, 17, health_fill, 3, true);

    // Age (top-right)
    render_number(100, 2, (int)g_pet.age_ticks);
}

static void draw_pet_screen(void) {
    render_clear();
    draw_status_bar();

    if (!pet_is_alive(&g_pet)) {
        // TODO: draw death sprite
        render_rect(56, 24, 16, 16, false);
        render_flush();
        return;
    }

    // Draw pet sprite centered
    render_sprite(56, 24, &sprite_egg);

    // Indicators
    if (g_pet.sick)      render_rect(110, 2, 5, 5, true);   // sick dot
    if (g_pet.sleeping)  render_hline(106, 8, 10);

    render_flush();
}

static void draw_menu_screen(void) {
    render_clear();
    render_rect(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, false);

    for (int i = 0; i < MENU_COUNT; i++) {
        int bx = 8 + i * 30;
        render_rect(bx, 20, 24, 24, false);
        if ((MenuItem)i == g_menu_sel)
            render_rect(bx + 1, 21, 22, 22, true);
        // Label: simple placeholder — full text rendering can be added later
        render_number(bx + 8, 52, i);
    }
    render_flush();
}

static void handle_input_pet(void) {
    if (btn_just_pressed(BTN_A)) {
        g_screen    = SCREEN_MENU;
        g_menu_sel  = MENU_FEED;
    }
    if (btn_just_pressed(BTN_B)) {
        g_screen = SCREEN_STATUS;
    }
}

static void handle_input_menu(void) {
    if (btn_just_pressed(BTN_LEFT))  g_menu_sel = (g_menu_sel + MENU_COUNT - 1) % MENU_COUNT;
    if (btn_just_pressed(BTN_RIGHT)) g_menu_sel = (g_menu_sel + 1) % MENU_COUNT;

    if (btn_just_pressed(BTN_A)) {
        switch (g_menu_sel) {
            case MENU_FEED:  pet_feed(&g_pet);          break;
            case MENU_PLAY:  pet_play(&g_pet);          break;
            case MENU_MED:   pet_medicate(&g_pet);      break;
            case MENU_SLEEP: pet_toggle_sleep(&g_pet);  break;
            default: break;
        }
        g_screen = SCREEN_PET;
    }
    if (btn_just_pressed(BTN_B)) {
        g_screen = SCREEN_PET;
    }
}

static void handle_input_status(void) {
    if (btn_just_pressed(BTN_B) || btn_just_pressed(BTN_A))
        g_screen = SCREEN_PET;
}

static void draw_status_screen(void) {
    render_clear();
    render_rect(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, false);
    render_number(10, 10, g_pet.hunger);
    render_number(10, 20, g_pet.happiness);
    render_number(10, 30, g_pet.health);
    render_number(10, 40, (int)g_pet.stage);
    render_flush();
}

void game_run(void) {
    if (!platform_storage_load(&g_pet, sizeof(g_pet)))
        pet_init(&g_pet);

    platform_display_init();
    render_init();

    g_last_pet_tick = platform_time_ms();
    g_last_save     = g_last_pet_tick;

    for (int b = 0; b < BTN_COUNT; b++)
        g_btn_prev[b] = false;

    while (!platform_should_quit()) {
        platform_poll_events();

        uint32_t now = platform_time_ms();

        if (now - g_last_pet_tick >= PET_TICK_MS) {
            pet_tick(&g_pet);
            g_last_pet_tick = now;
        }

        if (now - g_last_save >= AUTOSAVE_MS) {
            platform_storage_save(&g_pet, sizeof(g_pet));
            g_last_save = now;
        }

        switch (g_screen) {
            case SCREEN_PET:
                handle_input_pet();
                draw_pet_screen();
                break;
            case SCREEN_MENU:
                handle_input_menu();
                draw_menu_screen();
                break;
            case SCREEN_STATUS:
                handle_input_status();
                draw_status_screen();
                break;
        }

        platform_delay_ms(33);  // ~30 fps
    }

    platform_storage_save(&g_pet, sizeof(g_pet));
}
