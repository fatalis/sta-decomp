#include "common.h"
#include "game/core.h"

s32 Res_WaitRead(ResTask *o) {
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

s32 Res_Open(ResTask *o, const char *name) {
    FileHandle *h = Arc_FindByHash(File_HashName(name));

    o->file = h;
    o->size = File_GetSize(h);
    o->remaining = o->size;
    o->unk_34 = frame_counter;
    File_GetEntry(o->file, &o->lz.entry);
    return 1;
}
