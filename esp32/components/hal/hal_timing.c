#include "platform.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

uint32_t platform_time_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

void platform_delay_ms(uint32_t ms) {
    vTaskDelay(pdMS_TO_TICKS(ms));
}
