#include "common.h"
#include "game/ee_types.h"

extern PadPort gSoundDriverCallBss_004B6A00[];

s32 Pad_GetButtons_1_001D7AF0(s32 i, s32 j)
{
    return gSoundDriverCallBss_004B6A00[i * 4 + j].x68;
}
