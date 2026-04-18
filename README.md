# simfriend

A virtual pet handheld device inspired by early 2000s digital pets, implemented as ESP32 firmware with a desktop SDL2 simulator for fast development.

## Overview

The firmware targets ESP32/ESP32-S3 boards with a small pixel display, a few buttons, and an optional buzzer. A platform abstraction layer separates hardware interfaces from core game logic, so the same pet state machine, rendering, and rules run unchanged on both the simulator and the device.

## Features

- Persistent pet with hunger, happiness, health, age, and life stages (egg → baby → child → teen → adult)
- Time-based state progression with periodic ticks
- Sprite-based 128×64 pixel rendering
- Button-driven interaction menus (feed, play, medicate, sleep)
- Optional sound effects via buzzer/SDL audio
- Save/load to flash (NVS) on device, or a local `.sav` file in the simulator
- SDL2 simulator with 4× upscaled display for desktop development

## Building the Simulator

**Dependencies:** SDL2 (`libsdl2-dev` on Debian/Ubuntu, `sdl2` on Arch)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/simfriend
```

### Simulator Controls

| Key        | Action  |
|------------|---------|
| Z          | A button |
| X          | B button |
| Left arrow | Left    |
| Right arrow| Right   |
| Escape     | Quit    |

From the main pet screen, **A** opens the action menu and **B** shows the status screen. In the menu, use Left/Right to select an action and A to confirm.

## Building for ESP32

Requires [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/).

```bash
cd esp32
idf.py set-target esp32   # or esp32s3
idf.py build
idf.py flash
```

Before building, configure your hardware in `esp32/components/hal/`:

| File             | What to set                              |
|------------------|------------------------------------------|
| `hal_display.c`  | SPI/I2C bus and display driver (e.g. SSD1306) |
| `hal_input.c`    | GPIO pins for each button (default: 12–15, active-low) |
| `hal_audio.c`    | Buzzer GPIO pin (default: 26)            |

## Project Structure

```
src/
  platform.h             — interface every platform must implement
  core/
    pet.h / pet.c        — pet state machine
    render.h / render.c  — framebuffer drawing, sprites, digits
    game.h / game.c      — main loop and screen state machine
  sim/
    main.c               — SDL2 entry point
    display.c            — SDL2 window and pixel rendering
    input.c              — keyboard → button mapping
    audio.c              — SDL2 sine-wave beeper
    storage.c            — file-based save (simfriend.sav)
    timing.c             — SDL_GetTicks / SDL_Delay

esp32/
  main/main.c            — app_main → game_run()
  components/hal/        — ESP-IDF implementations of platform.h
```

## Tuning

- **Pet tick rate:** `PET_TICK_MS` in `src/core/game.h` — how often the pet ages (default: 60 s real time). Lower it during balancing.
- **Sprite format:** 1-bit packed, row-major, MSB = leftmost pixel. Pass a `Sprite` struct to `render_sprite()`. See `sprite_egg` in `game.c` for an example.

## License

See [LICENSE](LICENSE).
