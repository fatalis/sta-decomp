#include "game/sound.h"
#include "sdk/string.h"

s32 Strm_DrvGetStatus(void) {
    SndDrv_Call(5, 1, 0x03030000);
}

void Strm_DrvCloseFile(s32 ch) {
    SndDrv_Call1(5, 1, 0x03040000, ch);
}

void Strm_DrvStop(s32 ch) {
    SndDrv_Call1(5, 1, 0x03070000, ch);
}

void Strm_DrvSetVolume(s32 ch, u16 volume0, u16 volume1) {
    SndDrv_CallArgs(5, 1, 0x3090000, ch, volume0, volume1);
}

s32 Strm_DrvSetMode(s32 ch, s32 loop) {
    SndDrv_CallArgs(5, 1, 0x3060000, ch, loop);
}

s32 Strm_DrvOpen(s32 ch, s32 lsn, s32 buf_size) {
    return SndDrv_CallArgs(5, 1, 0x3020000, ch, lsn, buf_size) != 0;
}

s32 Strm_DrvOpenFile(s32 ch, void *name, s32 buf_size) {
    s32 len = strlen(name);

    if (!SndDrv_CallArgs(5, 1, 0x3010000, ch, buf_size)) {
        SndDrv_CallArgs(5, 1, 0x3040000, ch);
        return 0;
    }
    if (!SndDrv_CallWithData(5, 1, len + 1, 0, ch | 0x30C0000, name)) {
        SndDrv_Call1(5, 1, 0x3040000, ch);
        return 0;
    }
    return 1;
}

void Strm_DrvClose(void) {
    if (strm_drv_active != 0) {
        SndDrv_Call(5, 1, 0x40000);
        strm_drv_active = 0;
    }
}

void Strm_DrvInit(void) {
    if (strm_drv_active != 1) {
        SndDrv_Call(5, 1, 0x30000);
        strm_drv_active = 1;
    }
}
