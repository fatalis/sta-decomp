#include "common.h"
#include "game/ee_types.h"

extern PadPort gSoundDriverCallBss_004B6A00[];

void Pad_SetEnabled_0_001D7D90(s32 i, s32 j, u8 v)
{
    gSoundDriverCallBss_004B6A00[i * 4 + j].x82 = v;
}

