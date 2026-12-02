#include "common.h"
#include "game/core.h"

s32 Res_WaitRead(ResTask *task) {
    return File_WaitRead(task->file, 0);
}

s32 Res_Close(ResTask *task) {
    if (task->file) {
        File_Close(task->file);
    }
    task->file = NULL;
    return 1;
}

s32 Res_Read(ResTask *task, s32 size) {
    return File_Read(task->file, task->buf, 0x80000, 0);
}

s32 Res_Open(ResTask *task, const char *name) {
    FileHandle *file = Arc_FindByHash(File_HashName(name));

    task->file = file;
    task->size = File_GetSize(file);
    task->remaining = task->size;
    task->open_frame = frame_counter;
    File_GetEntry(task->file, &task->lz.entry);
    return 1;
}
