#include "pet.h"

#define TICK_HUNGER_RATE    3
#define TICK_HAPPY_DECAY    2
#define SICK_HEALTH_DRAIN   5
#define HUNGRY_HEALTH_DRAIN 2
#define TICKS_PER_STAGE     (24 * 60)   // ~24 hours at 1 tick/min

static uint8_t clamp(int v) {
    if (v < 0) return 0;
    if (v > 100) return 100;
    return (uint8_t)v;
}

void pet_init(PetState *pet) {
    pet->hunger     = 20;
    pet->happiness  = 80;
    pet->health     = 100;
    pet->age_ticks  = 0;
    pet->stage      = STAGE_EGG;
    pet->sleeping   = false;
    pet->sick       = false;
}

void pet_tick(PetState *pet) {
    if (!pet_is_alive(pet)) return;

    pet->age_ticks++;

    // Advance stage
    if (pet->stage < STAGE_ADULT &&
        pet->age_ticks >= (uint32_t)(pet->stage + 1) * TICKS_PER_STAGE) {
        pet->stage++;
    }

    if (pet->sleeping) return;

    pet->hunger = clamp(pet->hunger + TICK_HUNGER_RATE);
    pet->happiness = clamp(pet->happiness - TICK_HAPPY_DECAY);

    if (pet->hunger >= 80)
        pet->health = clamp(pet->health - HUNGRY_HEALTH_DRAIN);

    if (pet->sick)
        pet->health = clamp(pet->health - SICK_HEALTH_DRAIN);

    // Random sickness (roughly 0.5% chance per tick)
    // Caller can seed; using a simple LCG isn't great but avoids a rand() dependency
    // TODO: wire up a better random source via platform
    if (pet->hunger > 60 && pet->happiness < 30 && !pet->sick)
        pet->sick = true;
}

void pet_feed(PetState *pet) {
    if (!pet_is_alive(pet)) return;
    pet->hunger    = clamp(pet->hunger - 30);
    pet->happiness = clamp(pet->happiness + 5);
}

void pet_play(PetState *pet) {
    if (!pet_is_alive(pet) || pet->sleeping) return;
    pet->happiness = clamp(pet->happiness + 20);
    pet->hunger    = clamp(pet->hunger + 5);
}

void pet_medicate(PetState *pet) {
    if (!pet_is_alive(pet)) return;
    if (pet->sick) {
        pet->sick = false;
        pet->health = clamp(pet->health + 20);
    }
}

void pet_toggle_sleep(PetState *pet) {
    if (!pet_is_alive(pet)) return;
    pet->sleeping = !pet->sleeping;
    if (pet->sleeping)
        pet->happiness = clamp(pet->happiness + 10);
}

bool pet_is_alive(const PetState *pet) {
    return pet->health > 0;
}
