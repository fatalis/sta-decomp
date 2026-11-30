#include "common.h"
#include "game/ee_types.h"

extern PadPort gPadState_004B6900[];

void Pad_RequestDigital_3_001D7DB8(s32 i, s32 j, s8 v)
{
    PadPort *e = &gPadState_004B6900[i * 4 + j];
    e->x180 = v;
    e->x17F = 0;
}
