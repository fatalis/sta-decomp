#include "common.h"
#include "game/core.h"

s32 Res_GetPackedOffset(ResTask *task) {
    return Lz_GetPackedOffset(&task->lz);
}

s32 Res_LzStep(ResTask *task, s32 steps) {
    return Lz_StreamStep(&task->lz, steps);
}

s32 Res_LzInit(ResTask *task, void *dst, void *src, s32 unused) {
    return Lz_StreamInit(&task->lz, dst, src);
}
