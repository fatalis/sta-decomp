#include "game/gfx.h"
#include "game/gfx_types.h"
#include "game/math.h"
#include "sdk/string.h"

Glow *Glow_Get(s32 i) {
    return &glows[i];
}

void Glow_OffsetAll(Vec *offset) {
    s32 i;
    Glow *glow = glows;

    for (i = 0; i < 256; i++, glow++) {
        if (glow->used) {
            f32 radius = glow->radius;

            sceVu0AddVector(&glow->pos, &glow->pos, offset);
            glow->pos.w = -1.0 / (radius * radius);
        }
    }
}

void Glow_Reset(void) {
    s32 i;
    s32 j;
    GlowList *list;
    s32 kept;
    Glow *glow;

    for (i = 0; i < 8; i++) {
        list = &glow_pool.lists[i];
        kept = 0;
        for (j = 0; j < list->n; j++) {
            u16 id = list->idx[j];

            glow = &glows[id];
            if (kept != j) {
                list->idx[kept] = id;
            }

            if (!glow->released) {
                kept++;
            }
        }

        list->n = kept;
    }

    for (i = 0; i < 256; i++) {
        glow = &glows[i];
        if (glow->used) {
            sceVu0CopyVector(&glow->regs[gs_dbuff_index].pos, &glow->pos);
        }
    }
}

void Glow_GetParams(s32 id, Vec *pos, Vec *color, f32 *radius, f32 *height) {
    Glow *glow;

    glow = &glows[id];
    sceVu0CopyVector(pos, &glow->pos);
    sceVu0CopyVector(color, &glow->regs[gs_dbuff_index].color);
    if (radius != NULL) {
        *radius = glow->radius;
    }

    if (height != NULL) {
        *height = glow->height;
    }
}

void Glow_SetParams(s32 id, Vec *pos, Vec *color, f32 radius, f32 height) {
    f32 h;
    s32 i;
    Glow *glow;
    GlowRegs *regs;

    glow = &glows[id];
    h = height;
    if (!glow->used) {
        h = -1.0f;
    }

    i = 0;
    regs = glow->regs;
    do {
        sceVu0CopyVector(&regs->pos, pos);
        sceVu0CopyVector(&regs->color, color);
        regs->pos.w = -1.0f / (radius * radius);
        i += 1;
        regs->color.w = h;
        regs++;
    } while (i < 2);

    sceVu0CopyVector(&glow->pos, &glow->regs[0].pos);
    glow->radius = radius;
    glow->height = h;
}

s32 Glow_UploadList(s32 count, s32 *ids) {
    s32 i;
    s32 sent;
    Glow *glow;
    s32 total;
    Qword *dst;
    s32 *id_ptr;
    s32 vu_addr;
    Qword tag;

    i = 0;
    sent = 0;
    if (i < count) {
        id_ptr = ids;
        total = count;
        vu_addr = 0x3C;
        do {
            glow = &glows[*id_ptr];
            dst = GsPkt_Alloc(1);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)&glow->regs[gs_dbuff_index];
            tag.w[3] = vu_addr | 0x6C020000;
            dst->q = tag.q;
            i++;
            sent++;
            id_ptr++;
            vu_addr += 2;
        } while (i < total);
    }

    GsPkt_Commit();

    return sent;
}

s32 Glow_FindNear(s64 kinds, s32 max, s32 *ids, Vec *pos, s32 unused) {
    s32 j;
    s32 i;
    s32 n;
    s32 id;
    u16 *count;
    u16 *entry;
    Glow *glow;
    f32 reach;

    n = 0;
    for (i = 0; i < 8; i++) {
        count = &glow_pool.lists[i].n;
        if (kinds & (1 << i)) {
            for (j = 0, entry = count; j < *count; j++, entry++) {
                id = entry[1];
                glow = &glows[id];
                reach = glow->radius + pos->w;
                if (Vec_DistSq(&glow->regs[gs_dbuff_index].pos, pos) < reach * reach) {
                    ids[n++] = id;
                    if (n == max) {
                        return n;
                    }
                }
            }
        }
    }

    return n;
}

void Glow_Release(s32 id) {
    Glow *glow = &glows[id];

    glow->released = 1;
    glow->used = 0;
    glow_pool.free[glow_pool.free_count++] = id;
    glow_pool.count--;
}

s32 Glow_Add(s32 kind, Vec *pos, Vec *color, f32 radius, f32 height) {
    Vec pos_reg;
    Vec color_reg;
    Glow *glow;
    s32 i;
    s32 idx;

    idx = glow_pool.free[--glow_pool.free_count];
    glow = &glows[idx];
    memset(glow, 0, sizeof(*glow));
    sceVu0CopyVector(&pos_reg, pos);
    sceVu0CopyVector(&color_reg, color);
    color_reg.w = height;
    pos_reg.w = -1.0f / (radius * radius);
    glow->radius = radius;
    glow->height = height;
    glow->flags = 0;
    glow->used = 1;
    glow->kind = kind;
    glow_pool.lists[kind].idx[glow_pool.lists[kind].n++] = idx;
    for (i = 0; i < 2; i++) {
        sceVu0CopyVector(&glow->regs[i].pos, &pos_reg);
        sceVu0CopyVector(&glow->regs[i].color, &color_reg);
    }

    sceVu0CopyVector(&glow->pos, &pos_reg);

    return idx;
}

void Glow_Init(void) {
    s32 i;

    glow_pool.count = 0;
    glow_pool.free_count = 0x100;
    for (i = 7; i >= 0; i--) {
        glow_pool.lists[i].n = 0;
    }

    for (i = 0; i < 256; i++) {
        glow_pool.free[0xFF - i] = i;
    }
}

Glow glows[256];
GlowPool glow_pool;
