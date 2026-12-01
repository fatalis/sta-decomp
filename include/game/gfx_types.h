/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_GFX_TYPES_H
#define GAME_GFX_TYPES_H

#include "common.h"
#include "sdk/libvu0.h"

/* A glow that fades out over a time (GlowFx_Start / GlowFx_Stop): its Glow_Add handle and the
 * values GlowFx_Update scales down by the time left. */
typedef struct {
    s32 glow; /* 0x00 -1 free */
    f32 time; /* 0x04 left */
    f32 duration; /* 0x08 0: no fade */
    u8 pad_0C[4];
    sceVu0FVECTOR pos; /* 0x10 Glow_SetParams' arguments */
    sceVu0FVECTOR color; /* 0x20 */
    f32 radius; /* 0x30 */
    f32 height; /* 0x34 */
    u8 pad_38[8];
} GlowFxSlot;

/* text_colour_bss_0030D9A0. */
typedef struct {
    union { /* 0x000 */
        s8 x0[0x60];
        struct {
            f32 x0f[2][2][4];
            f32 x40[4];
            s32 x50;
            f32 x54;
            f32 x58;
            s32 x5C;
        };
        struct {
            u8 q7_0[0x4c];
            f32 x4C;
            struct {
                u8 b50_0 : 1;
                u8 : 7;
            };
        };
        struct {
            u8 qA_0[0x50];
            struct {
                u8 b50_0_ : 1;
                u8 b50_1 : 1;
                u8 b50_2w6 : 6;
            };
        };
    };
} TextColourSlot;
#endif
