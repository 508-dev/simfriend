#include "../platform.h"
#include <SDL2/SDL.h>
#define _USE_MATH_DEFINES
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define SAMPLE_RATE 44100

static SDL_AudioDeviceID s_audio_dev;
static int  s_beep_freq;
static int  s_beep_samples_left;
static int  s_sample_idx;

static void beep_callback(void *userdata, uint8_t *stream, int len) {
    (void)userdata;
    int16_t *buf = (int16_t *)stream;
    int n = len / 2;
    for (int i = 0; i < n; i++) {
        if (s_beep_samples_left > 0) {
            double t = (double)s_sample_idx / SAMPLE_RATE;
            buf[i] = (int16_t)(6000.0 * sin(2.0 * M_PI * s_beep_freq * t));
            s_sample_idx++;
            s_beep_samples_left--;
        } else {
            buf[i] = 0;
        }
    }
}

static bool s_audio_init = false;

static void ensure_audio_init(void) {
    if (s_audio_init) return;
    SDL_AudioSpec want = {
        .freq     = SAMPLE_RATE,
        .format   = AUDIO_S16SYS,
        .channels = 1,
        .samples  = 512,
        .callback = beep_callback,
    };
    SDL_AudioSpec got;
    s_audio_dev = SDL_OpenAudioDevice(NULL, 0, &want, &got, 0);
    if (s_audio_dev > 0) SDL_PauseAudioDevice(s_audio_dev, 0);
    s_audio_init = true;
}

void platform_audio_beep(int freq_hz, int duration_ms) {
    ensure_audio_init();
    if (s_audio_dev == 0) return;
    SDL_LockAudioDevice(s_audio_dev);
    s_beep_freq         = freq_hz;
    s_beep_samples_left = (SAMPLE_RATE * duration_ms) / 1000;
    s_sample_idx        = 0;
    SDL_UnlockAudioDevice(s_audio_dev);
}
