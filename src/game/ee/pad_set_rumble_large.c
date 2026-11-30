#include "common.h"
#include "game/ee_types.h"

extern PadPort gPadState_004B6900[];

void Pad_SetRumbleLarge_2_001D7D58(s32 i, s32 j, u16 v)
{
    PadPort *e = &gPadState_004B6900[i * 4 + j];
    if (e->x182)
        e->x174 = v;
}
