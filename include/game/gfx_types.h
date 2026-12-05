#ifndef GAME_GFX_TYPES_H
#define GAME_GFX_TYPES_H

#include "common.h"
#include "game/libvu0.h"

/* A glow that fades out over a time (GlowFx_Start / GlowFx_Stop): its Glow_Add handle and the
 * values GlowFx_Update scales down by the time left. */
typedef struct {
    s32 glow; /* -1 free */
    f32 time; /* left */
    f32 duration; /* 0: no fade */
    u8 pad_0C[4];
    Vec pos; /* Glow_SetParams' arguments */
    Vec color;
    f32 radius;
    f32 height;
    u8 pad_38[8];
} GlowFxSlot;

/* A glow's position and colour as the VU1 program reads them, one copy per frame buffer
 * (Glow_UploadList). */
typedef struct {
    Vec pos; /* w: -1 / radius^2 */
    Vec color; /* w: the height, -1 while off */
} GlowRegs;

/* A glow: a sphere of light the models near it are lit by (Glow_Add, Glow_FindNear). */
typedef struct {
    GlowRegs regs[2];
    Vec pos; /* w: -1 / radius^2 */
    union {
        s32 flags;
        struct {
            u8 used : 1;
            u8 released : 1; /* Glow_Release: Glow_Reset drops it from its kind's list */
            u8 kind : 6; /* GlowPool.lists index */
        };
    };
    f32 radius;
    f32 height;
    s32 unk_5C;
} Glow;

#define GLOW_KIND_COUNT 8 /* GlowPool.lists: one list per Glow.kind */

/* The glows of one kind (Glow.kind), by index into glows. */
typedef struct {
    u16 n;
    u16 idx[64];
} GlowList;

/* The glow pool's bookkeeping: the glows in use, the free indices (a stack) and the lists. */
typedef struct {
    s32 count;
    s32 free_count;
    s32 free[256];
    GlowList lists[GLOW_KIND_COUNT];
} GlowPool;

extern GlowPool glow_pool;
extern Glow glows[256];

Glow *Glow_Get(int i);
#endif
