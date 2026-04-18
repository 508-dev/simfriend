#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    STAGE_EGG = 0,
    STAGE_BABY,
    STAGE_CHILD,
    STAGE_TEEN,
    STAGE_ADULT,
} PetStage;

typedef struct {
    uint8_t   hunger;      // 0-100, higher = more hungry
    uint8_t   happiness;   // 0-100
    uint8_t   health;      // 0-100
    uint32_t  age_ticks;
    PetStage  stage;
    bool      sleeping;
    bool      sick;
} PetState;

void pet_init(PetState *pet);
void pet_tick(PetState *pet);      // call once per game tick
void pet_feed(PetState *pet);
void pet_play(PetState *pet);
void pet_medicate(PetState *pet);
void pet_toggle_sleep(PetState *pet);
bool pet_is_alive(const PetState *pet);
