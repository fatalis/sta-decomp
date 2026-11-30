#include "common.h"
#include "game/ee_types.h"

extern PadPort gSoundDriverCallBss_004B6A00[];

u8 Pad_GetMode_0_001D7B18(s32 i, s32 j)
{
    return gSoundDriverCallBss_004B6A00[i * 4 + j].x7E;
}
