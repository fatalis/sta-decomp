#include "game/gfx_types.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/data.h"

s32 Glow_Add(s32 kind, f32 *a, f32 *b, f32 r, f32 h) {
    f32 v80[4];
    f32 v70[4];
    Glow *o;
    s32 i;
    s32 idx;

    idx = glow_init_bss_0030D180.free[--glow_init_bss_0030D180.free_count];
    o = &glows_0030D9A0[idx];
    memset(o, 0, sizeof(*o));
    sceVu0CopyVector(v80, a);
    sceVu0CopyVector(v70, b);
    v70[3] = h;
    v80[3] = -1.0f / (r * r);
    o->radius = r;
    o->height = h;
    o->flags = 0;
    o->used = 1;
    o->kind = kind;
    glow_init_bss_0030D180.lists[kind].idx[glow_init_bss_0030D180.lists[kind].n++] = idx;
    for (i = 0; i < 2; i++) {
        sceVu0CopyVector(o->regs[i].pos, v80);
        sceVu0CopyVector(o->regs[i].color, v70);
    }
    sceVu0CopyVector(o->pos, v80);
    return idx;
}
