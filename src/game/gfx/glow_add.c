#include "game/gfx_types.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"

s32 Glow_Add(s32 kind, f32 *pos, f32 *color, f32 radius, f32 height) {
    f32 pos_reg[4];
    f32 color_reg[4];
    Glow *glow;
    s32 i;
    s32 idx;

    idx = glow_pool.free[--glow_pool.free_count];
    glow = &glows[idx];
    memset(glow, 0, sizeof(*glow));
    sceVu0CopyVector(pos_reg, pos);
    sceVu0CopyVector(color_reg, color);
    color_reg[3] = height;
    pos_reg[3] = -1.0f / (radius * radius);
    glow->radius = radius;
    glow->height = height;
    glow->flags = 0;
    glow->used = 1;
    glow->kind = kind;
    glow_pool.lists[kind].idx[glow_pool.lists[kind].n++] = idx;
    for (i = 0; i < 2; i++) {
        sceVu0CopyVector(glow->regs[i].pos, pos_reg);
        sceVu0CopyVector(glow->regs[i].color, color_reg);
    }
    sceVu0CopyVector(glow->pos, pos_reg);
    return idx;
}
