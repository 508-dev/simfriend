#pragma once

// Milliseconds per pet state tick (real time). Decrease for faster aging.
#define PET_TICK_MS   60000u   // 1 minute
// Milliseconds between autosaves
#define AUTOSAVE_MS   30000u

void game_run(void);   // initializes everything and enters the main loop
