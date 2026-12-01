#include "common.h"
#include "game/core.h"

extern s32 game_main_sbss_00201E94;

s32 Res_ReleaseHandle(ResTask *o) {
    return File_WaitRead(o->file, 0);
}

s32 Res_Free(ResTask *o) {
    if (o->file) {
        File_Close(o->file);
    }
    o->file = NULL;
    return 1;
}

s32 Res_Read(ResTask *o, s32 size) {
    return File_Read(o->file, o->buf, 0x80000, 0);
}

s32 Res_Open(ResTask *o, s8 *name) {
    FileHandle *h = Arc_FindByHash(File_HashName(name));

    o->file = h;
    o->size = File_GetSize(h);
    o->remaining = o->size;
    o->unk_34 = game_main_sbss_00201E94;
    File_GetEntry(o->file, &o->lz.entry);
    return 1;
}
