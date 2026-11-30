#include "common.h"
#include "game/gfx_types.h"
typedef struct { u8 pad[0x22]; s16 x22; } Own;
typedef struct {
    s32 x0;
    s32 x4;
    s16 x8, xA, xC, xE;
    s16 x10, x12, x14, x16, x18, x1A, x1C, x1E;
    s32 x20;
    s32 x24;
    s32 x28;
    u8 pad[0xC];
} G;
extern G gTextureBss_004830C0;
extern VramBlk gVramBlocks_0047F0C0[];
extern TexHashNode gTextureHashBss_004800C0[];
extern u8 gTextureHashBss_0047F080[];
void memset(void *, s32, s32);
s32 Vram_AllocBlock_1_00176FB0(s16);

void Vram_Init_0_001781A0(s32 a0, s32 a1) {
    s32 i;
    s16 j;
    s16 k;

    memset(&gTextureBss_004830C0, 0, 0x38);
    gTextureBss_004830C0.x0 = (a0 + 0x1F) & ~0x1F;
    gTextureBss_004830C0.x4 = (a1 + 0x1F) & ~0x1F;
    memset(gTextureHashBss_0047F080, 0, 0x40);
    memset(gTextureHashBss_004800C0, 0, 0x3000);
    for (i = 0xFF; i >= 0; i--) {
        gTextureHashBss_004800C0[i].x22 = -1;
    }
    memset(gVramBlocks_0047F0C0, 0, 0x1000);
    gTextureBss_004830C0.xE = 0;
    gTextureBss_004830C0.xC = -1;
    gTextureBss_004830C0.xA = 0x100;
    gTextureBss_004830C0.x16 = 0;
    gTextureBss_004830C0.x14 = -1;
    gTextureBss_004830C0.x1A = 0;
    gTextureBss_004830C0.x18 = -1;
    gTextureBss_004830C0.x1C = -1;
    gTextureBss_004830C0.x1E = 0;
    gTextureBss_004830C0.x8 = 0;
    for (j = 0; j < 0x100; j++) {
        gTextureHashBss_004800C0[j].x1C = j + 1;
        gTextureHashBss_004800C0[j].x1E = j - 1;
    }
    gTextureHashBss_004800C0[0xFF].x1C = 0;
    gTextureHashBss_004800C0[0].x1E = 0xFF;
    gTextureBss_004830C0.x12 = 0x100;
    gTextureBss_004830C0.x10 = 0;
    for (k = 0; k < 0x100; k++) {
        gVramBlocks_0047F0C0[k].x0 = k + 1;
        gVramBlocks_0047F0C0[k].x2 = k - 1;
    }
    gVramBlocks_0047F0C0[0xFF].x0 = 0;
    gVramBlocks_0047F0C0[0].x2 = 0xFF;

    gTextureBss_004830C0.x12--;
    if (gVramBlocks_0047F0C0[0].x0 == 0) {
        gTextureBss_004830C0.x10 = -1;
    } else {
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[0].x0].x2 = gVramBlocks_0047F0C0[0].x2;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[0].x2].x0 = gVramBlocks_0047F0C0[0].x0;
        if (gTextureBss_004830C0.x10 == 0) gTextureBss_004830C0.x10 = gVramBlocks_0047F0C0[0].x0;
    }
    gTextureBss_004830C0.x16++;
    if (gTextureBss_004830C0.x14 == -1) {
        gTextureBss_004830C0.x14 = 0;
        gVramBlocks_0047F0C0[0].x0 = 0;
        gVramBlocks_0047F0C0[0].x2 = 0;
    } else {
        gVramBlocks_0047F0C0[0].x0 = gTextureBss_004830C0.x14;
        gVramBlocks_0047F0C0[0].x2 = gVramBlocks_0047F0C0[gTextureBss_004830C0.x14].x2;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[0].x0].x2 = 0;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[0].x2].x0 = 0;
        gTextureBss_004830C0.x14 = 0;
    }
    gTextureBss_004830C0.x1A++;
    if (gTextureBss_004830C0.x18 == -1) {
        gTextureBss_004830C0.x18 = 0;
        gVramBlocks_0047F0C0[0].x4 = 0;
        gVramBlocks_0047F0C0[0].x6 = 0;
    } else {
        gVramBlocks_0047F0C0[0].x4 = gTextureBss_004830C0.x18;
        gVramBlocks_0047F0C0[0].x6 = gVramBlocks_0047F0C0[gTextureBss_004830C0.x18].x6;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[0].x4].x6 = 0;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[0].x6].x4 = 0;
        gTextureBss_004830C0.x18 = 0;
    }
    gTextureBss_004830C0.x28 = 0;
    gTextureBss_004830C0.x20 = 0;
    gVramBlocks_0047F0C0[0].x8h = gTextureBss_004830C0.x0;
    gVramBlocks_0047F0C0[0].xAh = gTextureBss_004830C0.x4;
    for (k = gTextureBss_004830C0.x1C; k != -1; k = gTextureBss_004830C0.x1C) {
        ((Own *)gVramBlocks_0047F0C0[k].xC)->x22 = -1;
        Vram_AllocBlock_1_00176FB0(k);
    }
}

/* .bss */
VramBlk gVramBlocks_0047F0C0[0x100];
