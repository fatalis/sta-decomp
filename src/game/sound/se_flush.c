#include "game/data.h"
#include "game/sound.h"
extern s32 gSeBss_004BAA28[];
extern s32 D_004BA044[];
/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
u8 gSeFlushBss_004BA0E0[0x200];

u8 D_004BA040[0xa0];

void Se_FlushQueue(void) {
    s32 n = gSeFlushSbss_00202328 - gSeFlushBss_004BA0E0;
    if (n > 1) {
        SndDrv_CallWithData(4, 1, n, gSeFlushSdata_00201E3C, 0x1100, gSeFlushBss_004BA0E0);
        Se_ParseVoiceMap((s32)SndDrv_GetRecvBuffer());
    }
    gSeFlushBss_004BA0E0[0] = 0;
    gSeFlushSbss_00202328 = gSeFlushBss_004BA0E0 + 1;
    gSeFlushSdata_00201E3C = 1;
}

void Se_SetMode(s32 arg0) {
    (*gSeBss_004BAA28) = arg0;
    (*gSeDmaBss_004BAA24) = arg0;
}

void Se_SetMasterVolume(s32 arg0) {
    SndDrv_Call1(4, 1, 0x400, arg0 & 0xFFFF);
}

void Se_StopGroup(s32 arg0) {
    SndDrv_Call1(4, 1, 0x10300, arg0);
}

s32 Se_GetFlag(void) {
    return (*D_004BA044);
}

s32 Se_ReadStatus(void) {
    s32 r; u8 *s; s32 i; u8 *d;
    r = SndDrv_CallWithData(4, 1, 0, 0xA0, 0x810200, NULL);
    s = (u8 *)(s32)SndDrv_GetRecvBuffer(); d = D_004BA040; for (i = 0; i < 0xA0; i++) { *d = *s; s = s + 1; d = d + 1; }
    return r;
}
