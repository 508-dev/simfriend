#include "platform.h"
#include "driver/ledc.h"

#define BUZZER_GPIO    26
#define LEDC_CHANNEL   LEDC_CHANNEL_0
#define LEDC_TIMER     LEDC_TIMER_0
#define LEDC_SPEED     LEDC_LOW_SPEED_MODE

void platform_audio_beep(int freq_hz, int duration_ms) {
    ledc_timer_config_t timer = {
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz         = (uint32_t)freq_hz,
        .speed_mode      = LEDC_SPEED,
        .timer_num       = LEDC_TIMER,
    };
    ledc_timer_config(&timer);

    ledc_channel_config_t ch = {
        .channel    = LEDC_CHANNEL,
        .duty       = 512,  // 50% duty
        .gpio_num   = BUZZER_GPIO,
        .speed_mode = LEDC_SPEED,
        .timer_sel  = LEDC_TIMER,
    };
    ledc_channel_config(&ch);

    // TODO: use a timer or FreeRTOS task to stop after duration_ms
    // For now, caller is responsible or use vTaskDelay
    (void)duration_ms;
}
