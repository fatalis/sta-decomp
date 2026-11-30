#include "common.h"
#include "game/ee_types.h"
extern PadPort gPadState_004B6900[];
s32 Pad_RequestAnalog_3_001D7DE8(s32 i, s32 j, s32 v)
{
    PadPort *e = &gPadState_004B6900[i * 4 + j]; if (!(e->x17D & 1)) return 0; e->x180 = v; e->x17F = 1; return 1;
}
