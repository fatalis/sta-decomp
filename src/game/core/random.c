#include "common.h"
#include "game/core.h"

u32 Rand_Range(s32 max) {
    return Rand_Next() % (u32)(max + 1);
}
