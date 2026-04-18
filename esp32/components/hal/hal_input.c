#include "platform.h"
#include "driver/gpio.h"

// Map button IDs to GPIO pins — adjust for your wiring
static const int gpio_map[BTN_COUNT] = {
    [BTN_A]     = 12,
    [BTN_B]     = 13,
    [BTN_LEFT]  = 14,
    [BTN_RIGHT] = 15,
};

static bool s_init = false;

static void ensure_init(void) {
    if (s_init) return;
    for (int i = 0; i < BTN_COUNT; i++) {
        gpio_config_t cfg = {
            .pin_bit_mask = 1ULL << gpio_map[i],
            .mode         = GPIO_MODE_INPUT,
            .pull_up_en   = GPIO_PULLUP_ENABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type    = GPIO_INTR_DISABLE,
        };
        gpio_config(&cfg);
    }
    s_init = true;
}

bool platform_button_pressed(int btn) {
    if (btn < 0 || btn >= BTN_COUNT) return false;
    ensure_init();
    return gpio_get_level(gpio_map[btn]) == 0;  // active-low
}

void platform_poll_events(void) { /* no-op on ESP32 */ }
bool platform_should_quit(void) { return false; }
