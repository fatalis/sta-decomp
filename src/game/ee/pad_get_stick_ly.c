#include "common.h"
#include "game/ee_types.h"

extern PadPort gSoundDriverCallBss_004B6A00[];

u16 Pad_GetStickLY_0_001D7BB8(s32 i, s32 j)
{
    return gSoundDriverCallBss_004B6A00[i * 4 + j].x20;
}
