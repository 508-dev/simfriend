#include "platform.h"
#include "nvs_flash.h"
#include "nvs.h"
#include <string.h>

#define NVS_NAMESPACE  "simfriend"
#define NVS_KEY        "pet_state"

static bool s_nvs_init = false;

static void ensure_nvs(void) {
    if (s_nvs_init) return;
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }
    s_nvs_init = true;
}

void platform_storage_save(const void *data, size_t len) {
    ensure_nvs();
    nvs_handle_t h;
    if (nvs_open(NVS_NAMESPACE, NVS_READWRITE, &h) != ESP_OK) return;
    nvs_set_blob(h, NVS_KEY, data, len);
    nvs_commit(h);
    nvs_close(h);
}

bool platform_storage_load(void *data, size_t len) {
    ensure_nvs();
    nvs_handle_t h;
    if (nvs_open(NVS_NAMESPACE, NVS_READONLY, &h) != ESP_OK) return false;
    size_t actual = len;
    esp_err_t err = nvs_get_blob(h, NVS_KEY, data, &actual);
    nvs_close(h);
    return err == ESP_OK && actual == len;
}
