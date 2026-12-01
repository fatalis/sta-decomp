#include "game/core.h"
#include "sdk/string.h"
#include "game/sound.h"

typedef struct {
    u8 b0 : 3;
    u8 b3 : 3;
    u8 b6 : 2;
} G;

extern ImageLoadJob map_se_stream_bss_004BB110[16];
extern ImageSlot map_se_stream_bss_004BB050[];
extern MemPool *map_se_stream_sbss_002023B0;
extern s32 map_se_stream_sdata_00201E54;
extern G D_00222A54[];
extern s32 load_buf_00270F40[];

s32 Task_KillWrap(s32);
s32 Task_SetPriorityWrap(char *, s32, s32 *);
void Task_Register(void (*f)(void));

void ImageLoader_Update(void) {
    ImageSlot *s;
    ImageLoadJob *e;
    s32 i;
    FileHandle *h;
    u32 n;

    if (map_se_stream_sbss_002023B0 != NULL &&
            (!map_se_stream_sbss_002023B0->planned ||
                    map_se_stream_sbss_002023B0->dead_count == 0)) {
        if (map_se_stream_sdata_00201E54 == -1) {
            for (i = 0; i < 16; i++) {
                if (map_se_stream_bss_004BB110[i].done == 0 &&
                        map_se_stream_bss_004BB110[i].requested != 0) {
                    map_se_stream_sdata_00201E54 = i;
                    return;
                }
            }
            return;
        }
        e = &map_se_stream_bss_004BB110[map_se_stream_sdata_00201E54];
        s = &map_se_stream_bss_004BB050[map_se_stream_sdata_00201E54];
        if (e->block == NULL) {
            if (&e->size != NULL) {
                h = Arc_FindByHash((s32)File_HashName((s8 *)(e->name)));
                e->size = File_GetBufSize(h);
                File_Close(h);
            }
            e->task = Task_SetPriorityWrap(e->name, 0xFE, load_buf_00270F40);
            e->block = Pool_Alloc(map_se_stream_sbss_002023B0, e->size);
            Task_FlushWrap(e->task, 0);
            e->loaded = 0;
            s->loading = 1;
            return;
        }
        switch ((u8)Task_KillWrap(e->task)) {
        case 0:
            break;
        case 5:
            n = e->size - e->loaded;
            n = (n > 0x80000) ? 0x80000 : n;
            memcpy(e->block->addr + e->loaded, load_buf_00270F40, n);
            e->loaded += n;
            Task_RemoveWrap(e->task);
            break;
        case 3:
        case 6:
            if (e->done == 0) {
                s->image = map_se_stream_bss_004BB110[map_se_stream_sdata_00201E54].block;
                s->loading = 0;
                s->ready = 1;
                i = map_se_stream_sdata_00201E54;
                if (map_se_stream_bss_004BB110[i].task) {
                    Task_RunWrap(map_se_stream_bss_004BB110[i].task);
                    map_se_stream_bss_004BB110[i].task = 0;
                }
                memset(&map_se_stream_bss_004BB110[i], 0, 0x11C);
                e->done = 1;
                e->requested = 0;
                map_se_stream_sdata_00201E54 = -1;
            }
            break;
        case 1:
        case 2:
        case 4:
            D_00222A54[0].b3 = 4;
            break;
        }
    }
}

ImageSlot *ImageLoader_Request(const char *name, s32 idx) {
    ImageSlot *s;

    s = &map_se_stream_bss_004BB050[idx];
    if (s->image) {
        if (s->image && s->ready) {
            Pool_Free(map_se_stream_sbss_002023B0, s->image);
            s->image = 0;
            s->ready = 0;
            s->loading = 0;
            s->used = 0;
            s->freed = 1;
        }
        if (s->image) {
            Pool_Free(map_se_stream_sbss_002023B0, s->image);
        }
        if (map_se_stream_bss_004BB110[idx].task) {
            Task_RunWrap(map_se_stream_bss_004BB110[idx].task);
            map_se_stream_bss_004BB110[idx].task = 0;
        }
        memset(&map_se_stream_bss_004BB110[idx], 0, 0x11C);
    }
    strcpy(map_se_stream_bss_004BB110[idx].name, name);
    s->ready = 0;
    s->loading = 1;
    s->used = 0;
    map_se_stream_bss_004BB110[idx].requested = 1;
    return s;
}

void ImageLoader_SetPool(MemPool *pool) {
    map_se_stream_sbss_002023B0 = pool;
}

void ImageLoader_Init(void) {
    s32 i;
    ImageLoadJob *e;

    memset(map_se_stream_bss_004BB110, 0, 0x11C0);
    memset(map_se_stream_bss_004BB050, 0, 0xC0);
    Task_Register(ImageLoader_Update);
    e = map_se_stream_bss_004BB110;
    for (i = 0; i < 16; i++, e++) {
        if (e->task) {
            Task_RunWrap(e->task);
            e->task = 0;
        }
        memset(e, 0, 0x11C);
    }
}

void MapSe_BindBank(StamChunk *a0, s32 a1) {
    u32 i;
    u32 j;
    StamChunk *c;
    StamChunk *d;

    switch (a0->tag) {
    case 0x4D415453:
        c = (StamChunk *)((u8 *)a0 + a0->child_offset);
        for (i = 0; i < a0->child_count; i++) {
            if (c->tag ==
                    ("STSE"[0] | (("STSE")[1] << 8) | (("STSE")[2] << 16) | (("STSE")[3] << 24))) {
                d = (StamChunk *)((u8 *)c + c->child_offset);
                for (j = 0; j < c->child_count; j++) {
                    switch (d->tag) {
                    case 0x61444E53:
                        Snd_SetStreamParamF054((u8 *)d - (u8 *)a1, 0);
                        break;
                    case 0x62444E53:
                        Snd_SetStreamParamF064((u8 *)d - (u8 *)a1, 0);
                        break;
                    }
                    d = (StamChunk *)((u8 *)d + d->size);
                }
            }
            c = (StamChunk *)((u8 *)c + c->size);
        }
    }
}

/* .rodata */
/* .bss */
ImageLoadJob map_se_stream_bss_004BB110[16];
ImageSlot map_se_stream_bss_004BB050[0xc0 / sizeof(ImageSlot)];
s32 map_se_stream_sdata_00201E54 = -1;
MemPool *map_se_stream_sbss_002023B0;
