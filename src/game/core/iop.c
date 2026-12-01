#include "game/core.h"
#include "game/data.h"
#include "sdk/stdlib.h"
#include "sdk/sifdev.h"
#include "sdk/sifrpc.h"

typedef struct {
    s32 next;
    s32 len;
    s32 f8;
    s32 dsz;
} Ent;

extern u8 _end[];

void Iop_LoadModulesFromArc(s32 a0) {
    s32 *buf;
    s32 n;
    Ent *e;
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
    switch (buf[0]) {
    case 0x53585249:
        n = *(u16 *)((s8 *)buf + 0xC);
        e = (Ent *)((s8 *)buf + 0x10);
        for (i = 0; i < n; i++) {
            src = (s8 *)((s32)(e + 1) + ((e->dsz + 15) & ~15));
            len = e->len;
            mem = sceSifAllocIopHeap((len + 63) & ~63);
            r.src = (u32)src;
            r.dest = mem;
            r.size = len;
            r.u.attr = 0;
            sceSifSetDma(&r, 1);
            sceSifLoadModuleBuffer((void *)mem, 0, 0);
            sceSifFreeSysMemory(mem);
            e = (Ent *)((s8 *)e + e->next);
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
    game_main_sbss_00201F90 = n;
}

/* .rodata */
s32 game_main_sbss_00201F90;
