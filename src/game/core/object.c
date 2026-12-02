#include "common.h"
#include "game/core.h"

s32 Res_LzDone(s32 handle) {
    return Lz_StreamDone(&((ResTask *)handle)->lz);
}

s32 Res_LzStep(s32 handle, s32 steps) {
    return Lz_StreamStep(&((ResTask *)handle)->lz, steps);
}

s32 Res_LzInit(s32 handle, void *dst, void *src, s32 unused) {
    return Lz_StreamInit(&((ResTask *)handle)->lz, dst, src);
}
