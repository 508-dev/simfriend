#include "../platform.h"
#include <SDL2/SDL.h>

uint32_t platform_time_ms(void) {
    return SDL_GetTicks();
}

void platform_delay_ms(uint32_t ms) {
    SDL_Delay(ms);
}
