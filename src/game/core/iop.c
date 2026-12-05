#include "game/core.h"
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

void Iop_LoadModulesFromArc(s32 hash) {
    IrxPack *pack;
    s32 count;
    IrxPackEntry *entry;
    s32 i;
    s8 *src;
    s32 len;
    sptr iop_addr;
    FileHandle *file;
    s32 size;
    sceSifDmaData dma;

    file = Arc_FindByHash(hash);
    size = File_GetBufSize(file);
    pack = memalign(0x40, size);
    File_Close(file);
    Arc_LoadFileTo(hash, pack, size);
    switch (pack->magic) {
    case TAG_IRXS:
        count = pack->count;
        entry = (IrxPackEntry *)(pack + 1);
        for (i = 0; i < count; i++) {
            src = (s8 *)((sptr)(entry + 1) + ((entry->name_size + 15) & ~15));
            len = entry->size;
            iop_addr = sceSifAllocIopHeap((len + 63) & ~63);
            dma.src = (uptr)src;
            dma.dest = iop_addr;
            dma.size = len;
            dma.u.attr = 0;
            sceSifSetDma(&dma, 1);
            sceSifLoadModuleBuffer((void *)iop_addr, 0, 0);
            sceSifFreeSysMemory(iop_addr);
            entry = (IrxPackEntry *)((s8 *)entry + entry->next);
        }

        break;
    }

    free(pack);
}

static inline s32 Iop_SubInline(s32 a, s32 b) {
    return a - b;
}

static inline s32 Iop_ImageBaseInline(void) {
    return (sptr)text_start + 0x1000;
}

/* PORTING: reboots the IOP from the disc image and measures free EE memory for the PS2 memory
   layout. A host has no IOP: skip it and set mem_free_size to what the game's regions need. */
void Iop_Reboot(void) {
    s32 size;
    s32 *probe;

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
    size = Iop_SubInline(0x2000000, (sptr)_end + Iop_ImageBaseInline() + 0x1000) - 0x10;
    probe = malloc(size);
    if (probe != 0) {
        free(probe);
    }

    mem_free_size = size;
}

s32 mem_free_size;
