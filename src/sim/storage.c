#include "../platform.h"
#include <stdio.h>
#include <stdbool.h>

#define SAVE_FILE "simfriend.sav"

void platform_storage_save(const void *data, size_t len) {
    FILE *f = fopen(SAVE_FILE, "wb");
    if (!f) return;
    fwrite(data, 1, len, f);
    fclose(f);
}

bool platform_storage_load(void *data, size_t len) {
    FILE *f = fopen(SAVE_FILE, "rb");
    if (!f) return false;
    size_t n = fread(data, 1, len, f);
    fclose(f);
    return n == len;
}
