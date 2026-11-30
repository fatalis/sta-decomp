#include "common.h"
#include "game/data.h"

s32 Rand_Next_3_0015ED20(void) {
    gRandomNextSdata_00201C84 = gRandomNextSdata_00201C88 + (gRandomNextSdata_00201C84 * 0x85);
    gRandomNextSdata_00201C88 = (gRandomNextSdata_00201C84 * 5) + (gRandomNextSdata_00201C88 * 7);
    return gRandomNextSdata_00201C84 ^ gRandomNextSdata_00201C88;
}
