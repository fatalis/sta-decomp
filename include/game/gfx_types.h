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
    Vec pos; /* 0x10 Glow_SetParams' arguments */
    Vec color; /* 0x20 */
    f32 radius; /* 0x30 */
    f32 height; /* 0x34 */
    u8 pad_38[8];
} GlowFxSlot;

/* A glow's position and colour as the VU1 program reads them, one copy per frame buffer
 * (Glow_DrawList). */
typedef struct {
    sceVu0FVECTOR pos; /* w: -1 / radius^2 */
    sceVu0FVECTOR color; /* w: the height, -1 while off */
} GlowRegs;

/* A glow: a sphere of light the models near it are lit by (Glow_Add, Glow_FindNear). */
typedef struct {
    GlowRegs regs[2]; /* 0x00 */
    sceVu0FVECTOR pos; /* 0x40 w: -1 / radius^2 */
    union {
        s32 flags; /* 0x50 */
        struct {
            u8 used : 1;
            u8 released : 1; /* Glow_Enable: Glow_Reset drops it from its kind's list */
            u8 kind : 6;
        };
    };
    f32 radius; /* 0x54 */
    f32 height; /* 0x58 */
    s32 unk_5C;
} Glow;

/* The glows of one kind (Glow.kind), by index into glows_0030D9A0. */
typedef struct {
    u16 n;
    u16 idx[0x40];
} GlowList;

/* The glow pool's bookkeeping: the glows in use, the free indices (a stack) and the lists. */
typedef struct {
    s32 count; /* 0x000 */
    s32 free_count; /* 0x004 */
    s32 free[0x100]; /* 0x008 */
    GlowList lists[8]; /* 0x408 */
} GlowPool;

extern GlowPool glow_init_bss_0030D180;
extern Glow glows_0030D9A0[0x100];

Glow *Glow_Get(int i);
#endif
