#include "common.h"
#include "game/ee_types.h"

extern PadPort gPadState_004B6900[];

void Pad_ClearRepeat_3_001D7C80(s32 i, s32 j, u16 v)
{
    PadPort *e = &gPadState_004B6900[i * 4 + j];
    e->x164 &= ~v;
}
