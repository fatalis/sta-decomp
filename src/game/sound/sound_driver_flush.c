#include "game/data.h"
#include "game/sound.h"
#include "sdk/eekernel.h"
typedef struct { s32 a; s32 b; char pad[0x18]; } E;
extern s16 gStreamSbss_0020230C;
extern E gBgmBss_004B9F20[4];
extern s32 gBgmBss_004B9FA0[];
void* malloc(u32);

s32 SndDrv_FlushEffects(void)
{
    FlushCache(0);
    gSoundDriverFlushSbss_00202308 = 0x3FFF;
    {
        s32 v = gSoundDriverFlushSbss_00202308;
        SndDrv_CallArgs(5, 1, 0x50000, v, v);
    }
    gStreamSbss_0020230C = 0;
    FlushCache(0);
    return 1;
}

void SndDrv_SetPortParam(s32 i, s32 a, s32 b)
{
    if (i < 0 || i >= 4)
        return;
    if (a) {
        gBgmBss_004B9F20[i].a = a;
        gBgmBss_004B9F20[i].b = b;
    }
}

void SndDrv_SetReverb(s32 a, s32 b, s32 c)
{
    SndDrv_CallArgs(3, 1, 0x20D0000, a, b, c);
}

void SndDrv_AllocBuffer(void) {
    if (gSoundDriverFlushSbss_00202318 != 0) return;
    gSoundDriverFlushSbss_00202318 = (s32)malloc(0x8040);
    gBgmSbss_00202310 = (gSoundDriverFlushSbss_00202318 + 0x3F) & ~0x3F;
    gBgmBss_004B9FA0[0] = 0x40000;
    gBgmBss_004B9FB0[0] = 0x8000;
    D_004B9FB4[0] = 0x2000;
    gBgmSbss_00202314 = 0x8000;
}
