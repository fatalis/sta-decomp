#include "common.h"
#include "game/core.h"

s32 Obj_FreeTimer(s32 arg0) {
    Lz_StreamDone(arg0 + 0x20);
}

s32 Obj_SetTimer(s32 arg0, s32 arg1) {
    Lz_StreamStep(arg0 + 0x20, arg1);
}

void Obj_SetTimerEx(s32 arg0, s32 arg1, s32 arg2) {
    Lz_StreamInit(arg0 + 0x20, arg1, arg2);
}
