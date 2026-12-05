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

ResTask res_tasks[8];

void Res_Update(void) {
    Task_Update();
}

void Res_Free(ResTask *task) {
    Task_Free(task);
}

void Res_SetContinuous(ResTask *task, s32 value) {
    Task_SetContinuous(task, value);
}

void Res_Release(ResTask *task) {
    Task_Release(task);
}

void Res_Resume(ResTask *task) {
    Task_Resume(task);
}

s32 Res_GetState(ResTask *task) {
    return Task_GetState(task);
}

ResTask *Res_StartRead(const char *name, s16 priority, void *buf) {
    return Task_Request(name, priority, buf);
}

void Res_RegisterPoller(void (*poller)(s32)) {
    if (poller != NULL) {
        res_pollers[res_poller_count] = poller;
        res_poller_count += 1;
        Task_SetPollers(res_pollers, res_poller_count);
    }
}

void (*res_pollers[8])(s32);

s32 res_poller_count;
u8 load_buf[0x80000];

void Res_Init(void) {
    ResIo io = { Res_Open, Res_Read, Res_Close, Res_WaitRead };
    s32 i;

    for (i = 7; i >= 0; i--) {
        res_pollers[i] = NULL;
    }

    res_poller_count = 0;
    Task_SetPollers(res_pollers, 0);
    Task_Init(res_tasks, sizeof(ResTask), 8, &io);
}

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

StamChunk *Stam_FindChunk(StamChunk *chunk, s32 tag) {
    u32 j;
    StamChunk *child;
    StamChunk *cur;
    u32 i;
    u16 count;

    child = (StamChunk *)((s8 *)chunk + chunk->child_offset);
    cur = child;
    if (chunk->tag == tag) {
        return chunk;
    }

    if (chunk->tag == tag) {
        return chunk;
    }

    count = chunk->child_count;
    for (i = 0; i < count; i++) {
        if (cur->tag == tag) {
            return cur;
        }

        cur = (StamChunk *)((s8 *)cur + cur->size);
    }

    for (j = 0; j < chunk->child_count; j++) {
        cur = Stam_FindChunk(child, tag);
        if (cur != NULL) {
            return cur;
        }

        child = (StamChunk *)((s8 *)child + child->size);
    }

    return NULL;
}
