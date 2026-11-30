#include "game/texture.h"

typedef struct {
    s16 prev, next, fnext, fprev;
    u16 off, size;
    void *owner;
} VramBlock;
typedef struct {
    s32 x0;
    s32 x4;
    s16 freeHead, freeCount;
    s16 residentHead, residentCount;
} TextureLists;

extern TextureLists gTextureBss_004830C0;
extern VramBlock gVramBlocks_0047F0C0[];
extern ResidentTexture gTextureHashBss_004800C0[];
extern s32 gTexResidentSbss_00202018;
u16 Vram_AllocForTex_0_00176BF0(ResidentTexture *, u16);

ResidentTexture *Tex_Resident_0_001777C0(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1) {
    s16 index;
    ResidentTexture *slot;
    u16 block;

    index = gTextureBss_004830C0.freeHead;
    size = (size + 0x1F) & ~0x1F;
    gTextureBss_004830C0.freeCount--;
    if (index == gTextureHashBss_004800C0[index].next) {
        gTextureBss_004830C0.freeHead = -1;
    } else {
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[index].next].prev = gTextureHashBss_004800C0[index].prev;
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[index].prev].next = gTextureHashBss_004800C0[index].next;
        if (gTextureBss_004830C0.freeHead == index) gTextureBss_004830C0.freeHead = gTextureHashBss_004800C0[index].next;
    }

    gTextureBss_004830C0.residentCount++;
    if (gTextureBss_004830C0.residentHead == -1) {
        gTextureBss_004830C0.residentHead = index;
        gTextureHashBss_004800C0[index].next = index;
        gTextureHashBss_004800C0[index].prev = index;
    } else {
        gTextureHashBss_004800C0[index].next = gTextureBss_004830C0.residentHead;
        gTextureHashBss_004800C0[index].prev = gTextureHashBss_004800C0[gTextureBss_004830C0.residentHead].prev;
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[index].next].prev = index;
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[index].prev].next = index;
        gTextureBss_004830C0.residentHead = index;
    }

    gTexResidentSbss_00202018 = 0;
    slot = &gTextureHashBss_004800C0[index];
    slot->kind = 3;
    gTextureHashBss_004800C0[index].imageSize = size << 4;
    gTextureHashBss_004800C0[index].paletteSize = 0;
    gTextureHashBss_004800C0[index].size = size << 4;
    block = Vram_AllocForTex_0_00176BF0(slot,
        (u32)(gTextureHashBss_004800C0[index].imageSize + gTextureHashBss_004800C0[index].paletteSize + 15) >> 4);
    gTextureHashBss_004800C0[index].block = block;
    gTextureHashBss_004800C0[index].vramBase = gVramBlocks_0047F0C0[block].off;
    if (tex0) slot->tex0 = *tex0;
    if (tex1) gTextureHashBss_004800C0[index].tex1 = *tex1;
    gTextureHashBss_004800C0[index].tex0.TBP0 = gTextureHashBss_004800C0[index].vramBase;
    gTextureHashBss_004800C0[index].tex0.CBP = gTextureHashBss_004800C0[index].vramBase;
    gTexResidentSbss_00202018 = 0;
    return &gTextureHashBss_004800C0[index];
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sbss.c): gTexResidentSbss_00202018 */
s32 gTexResidentSbss_00202018;
#endif
