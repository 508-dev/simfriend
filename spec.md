# simfriend

ESP32 virtual-pet handheld device with SDL2 desktop simulator.

## Building the simulator

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/simfriend
```

Requires: `libsdl2-dev` (or `sdl2` on Arch/pacman).

## Architecture

```
src/
  platform.h          — interface every platform must implement
  core/
    pet.h / pet.c     — pet state machine (hunger, happiness, health, stages)
    render.h / render.c — framebuffer + sprite drawing; calls platform_display_flush
    game.h / game.c   — main loop, screen state machine, input routing
  sim/
    main.c            — SDL2 entry point
    display.c         — SDL2 window + pixel-upscaled rendering (SCALE=4)
    input.c           — keyboard → BTN_* mapping (Z=A, X=B, arrows=left/right)
    audio.c           — SDL2 audio device, sine-wave beeper
    storage.c         — file-based save (simfriend.sav)
    timing.c          — SDL_GetTicks / SDL_Delay

esp32/
  main/main.c         — app_main → game_run()
  components/hal/
    hal_display.c     — SPI/I2C display stub (fill in your driver)
    hal_input.c       — GPIO buttons, active-low, pins 12-15
    hal_audio.c       — LEDC PWM buzzer on GPIO 26
    hal_storage.c     — NVS flash
    hal_timing.c      — esp_timer + vTaskDelay
```

## Display

- 128×64 monochrome, one byte per pixel in the framebuffer (0=off, 1=on)
- `render_flush()` → `platform_display_flush()` — the platform converts to
  whatever wire format the physical display needs (packed 1-bit for SSD1306, etc.)

## Pet tick rate

`PET_TICK_MS` in `src/core/game.h` controls how fast the pet ages (default 60 s).
Lower it for faster testing. The simulator can also expose a time-acceleration
flag (not yet wired up).

## Adding sprites

Define a `Sprite` with packed 1-bit data (MSB = leftmost pixel per row) and pass
to `render_sprite(x, y, &spr)`. See `sprite_egg` in `game.c` for an example.

## ESP32 hardware notes

- Display driver (SSD1306, ST7565, etc.) wiring goes in `hal_display.c`
- Button GPIO pins are in `hal_input.c` gpio_map[]
- Buzzer GPIO is `BUZZER_GPIO` in `hal_audio.c`
- Build with `idf.py build` from the `esp32/` directory
