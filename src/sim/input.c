#include "../platform.h"
#include <SDL2/SDL.h>

// Keyboard mappings: Z=A, X=B, Left=Left, Right=Right
static const SDL_Keycode key_map[BTN_COUNT] = {
    [BTN_A]     = SDLK_z,
    [BTN_B]     = SDLK_x,
    [BTN_LEFT]  = SDLK_LEFT,
    [BTN_RIGHT] = SDLK_RIGHT,
};

bool platform_button_pressed(int btn) {
    if (btn < 0 || btn >= BTN_COUNT) return false;
    const uint8_t *keys = SDL_GetKeyboardState(NULL);
    SDL_Scancode sc = SDL_GetScancodeFromKey(key_map[btn]);
    return keys[sc] != 0;
}
