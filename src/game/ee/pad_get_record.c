#include "game/input_port.h"

extern InputPadRecord gSoundDriverCallBss_004B6A00[];

InputPadRecord *Pad_GetRecord_1_001D7B68(s32 i, s32 j)
{
    return &gSoundDriverCallBss_004B6A00[i * 4 + j];
}
