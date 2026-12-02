#include "game/core.h"
#include "game/data.h"
#include "sdk/stdlib.h"
#include "sdk/sifdev.h"
#include "sdk/sifrpc.h"

/* An archive file of IOP modules: magic 'IRXS', count entries from offset 0x10. */
typedef struct {
    s32 magic;
    s32 unk_4;
    s32 unk_8;
    u16 count;
    u16 unk_E;
} IrxPack;

/* One module of an IrxPack: a header of name_size bytes (16-aligned) after this record, then the
   module, size bytes; the next entry is next bytes on. */
typedef struct {
    s32 next;
    s32 size;
    s32 unk_8;
    s32 name_size;
} IrxPackEntry;

void Iop_LoadModulesFromArc(s32 a0) {
    IrxPack *buf;
    s32 n;
    IrxPackEntry *e;
    s32 i;
    s8 *src;
    s32 len;
    s32 mem;
    FileHandle *h;
    s32 sz;
    sceSifDmaData r;

    h = Arc_FindByHash(a0);
    sz = File_GetBufSize(h);
    buf = memalign(0x40, sz);
    File_Close(h);
    Arc_LoadFileTo(a0, buf, sz);
    switch (buf->magic) {
    case 0x53585249:
        n = buf->count;
        e = (IrxPackEntry *)(buf + 1);
        for (i = 0; i < n; i++) {
            src = (s8 *)((s32)(e + 1) + ((e->name_size + 15) & ~15));
            len = e->size;
            mem = sceSifAllocIopHeap((len + 63) & ~63);
            r.src = (u32)src;
            r.dest = mem;
            r.size = len;
            r.u.attr = 0;
            sceSifSetDma(&r, 1);
            sceSifLoadModuleBuffer((void *)mem, 0, 0);
            sceSifFreeSysMemory(mem);
            e = (IrxPackEntry *)((s8 *)e + e->next);
        }
        break;
    }
    free(buf);
}

static inline s32 sub(s32 a, s32 b) {
    return a - b;
}

static inline s32 top(void) {
    return (s32)func_00100000 + 0x1000;
}

static inline s32 add(s32 a, s32 b) {
    return a + b;
}

void Iop_Reboot(void) {
    s32 n;
    s32 *p;

    sceSifInitRpc(0);
    Cd_Init(0x200, 1);
    while (!(sceSifRebootIop("cdrom0:\\IOPRP250.IMG;1") != 0) != 0) {
    }
    while (!(sceSifSyncIop() != 0) != 0) {
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    sceFsReset();
    Cd_Init(0x200, 1);
    n = sub(0x2000000, (s32)_end + top() + 0x1000) - 0x10;
    p = malloc(n);
    if (p != 0) {
        free(p);
    }
    mem_free_size = n;
}

s32 mem_free_size;
