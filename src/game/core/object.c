#include "common.h"
#include "game/core.h"

s32 Obj_FreeTimer(s32 handle) {
    return Lz_StreamDone(&((ResTask *)handle)->lz);
}

s32 Obj_SetTimer(s32 handle, s32 steps) {
    return Lz_StreamStep(&((ResTask *)handle)->lz, steps);
}

s32 Obj_SetTimerEx(s32 handle, void *dst, void *src, s32 unused) {
    return Lz_StreamInit(&((ResTask *)handle)->lz, dst, src);
}
