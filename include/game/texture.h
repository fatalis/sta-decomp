#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "common.h"

typedef struct {
    u64 TBP0 : 14, TBW : 6, PSM : 6, TW : 4, TH : 4, TCC : 1, TFX : 2;
    u64 CBP : 14, CPSM : 4, CSM : 1, CSA : 5, CLD : 3;
} GsTexture0;

typedef struct {
    u64 LCM : 1, pad01 : 1, MXL : 3, MMAG : 1, MMIN : 3, MTBA : 1, pad10 : 9;
    u64 L : 2, pad21 : 11, K : 12, pad44 : 20;
} GsTexture1;

typedef struct {
    GsTexture0 tex0;
    GsTexture1 tex1;
    u32 vramBase;
    u16 size;
    u8 pad16[6];
    s16 next, prev;
    u16 index20;
    u16 block;
    s32 offset24;
    u8 kind : 3;
    u8 flags : 5;
    u8 pad29;
    u16 imageSize;
    u16 pad2C;
    u16 paletteSize;
} ResidentTexture;

/* One frame of a texture animation as the model file stores it (TexAnim_Register copies them):
 * the texture, its scroll step and wave, the sprite's rectangle and its GS blend. */
typedef struct {
    u64 hash; /* 0x00 Tex_Find's name hash */
    s16 step_u; /* 0x08 the scroll per tick, times the layer's scroll_u */
    s16 step_v;
    s16 wave_u; /* 0x0C the wave's amplitude */
    s16 wave_v;
    s16 wave_speed; /* 0x10 */
    u8 pad_12[2];
    s32 color; /* 0x14 the sprite colour (Draw_Sprite) */
    f32 size_u; /* 0x18 fractions of the texture */
    f32 size_v;
    f32 u; /* 0x20 */
    f32 v;
    struct {
        u8 a : 2;
        u8 b : 2;
        u8 c : 2;
        u8 d : 2;
    } alpha; /* 0x28 the GS ALPHA register */
    u8 alpha_fix; /* 0x29 */
    u8 pabe : 1; /* 0x2A the GS PABE register */
    u8 pad_2B[5];
} TexAnimFrame;

/* A frame's running state, in GS fixed point (1/16 texel). */
typedef struct {
    f32 u; /* 0x00 wraps at the texture's size */
    f32 v;
    f32 scroll_u; /* 0x08 TexAnim_SetScroll */
    f32 scroll_v;
    f32 phase_u; /* 0x10 the wave */
    f32 phase_v;
    f32 size_u; /* 0x18 */
    f32 size_v;
    ResidentTexture *texture; /* 0x20 */
    u16 width; /* 0x24 */
    u16 height;
    u16 wave; /* 0x28 the frame has a wave */
    u8 pad_2A[2];
} TexAnimLayer;

/* A texture animation: up to eight frames drawn into one resident texture. */
typedef struct {
    s32 id; /* 0x000 -1 free */
    u32 count; /* 0x004 frames */
    u32 ref; /* 0x008 */
    s32 size; /* 0x00C the texture's size in 256-byte blocks */
    u16 width; /* 0x010 */
    u16 height;
    u8 pad_14[4];
    GsTexture0 tex0; /* 0x018 */
    GsTexture1 tex1; /* 0x020 */
    ResidentTexture *texture; /* 0x028 the texture drawn into */
    s32 **file; /* 0x02C the model file holding the frames' textures */
    TexAnimFrame frames[8]; /* 0x030 */
    TexAnimLayer layers[8]; /* 0x1B0 */
} TexAnim;

typedef struct {
    s32 count; /* 0x000 */
    s32 pad_04;
    TexAnim anims[4]; /* 0x008 */
} TexAnimState;

ResidentTexture *TexAnim_GetFrame(s32 id);
void TexAnim_Release(s32 id, s32 **file);
void TexAnim_Register(s32 id, u32 n, TexAnimFrame *src, s32 **file);
ResidentTexture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1);
#endif
