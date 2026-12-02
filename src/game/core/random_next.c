#include "game/mdl.h"

s32 Rand_Next(void) {
    rand_state0 = rand_state1 + (rand_state0 * 0x85);
    rand_state1 = (rand_state0 * 5) + (rand_state1 * 7);

    return rand_state0 ^ rand_state1;
}

s32 rand_state0 = 0x74915435;
s32 rand_state1 = -0x17cacaac;
