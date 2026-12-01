#include "m2c.h"
#include "game/gfx.h"
#include "game/data.h"
#include "game/gfx_types.h"
#include "sdk/libvu0.h"
#include "game/math.h"

typedef struct {
    u16 n;
    u16 idx[64];
} G;

extern Glow glows_0030D9A0[];
extern s8 glow_init_bss_0030D180[];

void Glow_OffsetAll(f32 *d) {
    s32 i;
    Glow *e = glows_0030D9A0;

    for (i = 0; i < 256; i++, e++) {
        if (e->used) {
            f32 s = e->radius;

            sceVu0AddVector(e->pos, e->pos, d);
            e->pos[3] = -1.0 / (s * s);
        }
    }
}

void Glow_Reset(void) {
    s32 i;
    s32 j;
    G *g;
    s32 k;
    Glow *e;

    for (i = 0; i < 8; i++) {
        g = (G *)(glow_init_bss_0030D180 + i * 0x82 + 0x408);
        k = 0;
        for (j = 0; j < g->n; j++) {
            u16 v = g->idx[j];

            e = &glows_0030D9A0[v];
            if (k != j) {
                g->idx[k] = v;
            }
            if (!e->released) {
                k++;
            }
        }
        g->n = k;
    }
    for (i = 0; i < 0x100; i++) {
        e = &glows_0030D9A0[i];
        if (e->used) {
            sceVu0CopyVector(e->regs[sfx_all_sbss_00201F2C].pos, e->pos);
        }
    }
}

void Glow_GetParams(s32 arg0, s32 arg1, s32 arg2, f32 *arg3, f32 *arg4) {
    Glow *temp_16;

    temp_16 = &glows_0030D9A0[arg0];
    sceVu0CopyVector((void *)arg1, temp_16->pos);
    sceVu0CopyVector((void *)arg2, temp_16->regs[sfx_all_sbss_00201F2C].color);
    if (arg3 != NULL) {
        *arg3 = temp_16->radius;
    }
    if (arg4 != NULL) {
        *arg4 = temp_16->height;
    }
}

void Glow_SetParams(s32 arg0, u8 *arg1, u8 *arg2, f32 fparg0, f32 fparg1) {
    f32 var_f21;
    s32 var_20;
    Glow *temp_16;
    GlowRegs *var_19;

    temp_16 = &glows_0030D9A0[arg0];
    var_f21 = fparg1;
    if (!temp_16->used) {
        var_f21 = -1.0f;
    }
    var_20 = 0;
    var_19 = temp_16->regs;
    do {
        sceVu0CopyVector(var_19->pos, arg1);
        sceVu0CopyVector(var_19->color, arg2);
        var_19->pos[3] = -1.0f / (fparg0 * fparg0);
        var_20 += 1;
        var_19->color[3] = var_f21;
        var_19++;
    } while (var_20 < 2);
    sceVu0CopyVector(temp_16->pos, temp_16->regs[0].pos);
    temp_16->radius = fparg0;
    temp_16->height = var_f21;
}

s32 Glow_DrawList(s32 n, s32 *ids) {
    s32 i;
    s32 cnt;
    Glow *base;
    s32 m;
    Qword *p;
    s32 *q;
    s32 k;
    Qword t;

    i = 0;
    cnt = 0;
    if (i < n) {
        q = ids;
        m = n;
        k = 0x3C;
        do {
            base = &glows_0030D9A0[*q];
            p = (Qword *)GsPkt_Alloc(1);
            t.q = 0;
            t.w[0] = 0x30000002;
            t.w[1] = (u32)&base->regs[sfx_all_sbss_00201F2C];
            t.w[3] = k | 0x6C020000;
            p->q = t.q;
            i++;
            cnt++;
            q++;
            k += 2;
        } while (i < m);
    }
    GsPkt_Commit();
    return cnt;
}

s32 Glow_FindNear(s64 arg0, s32 arg1, s32 *arg2, f32 *arg3) {
    s32 j;
    s32 i;
    s32 n;
    s32 id;
    s8 *s1;
    u16 *cnt;
    u16 *fp;
    Glow *e;
    f32 r;

    n = 0;
    s1 = glow_init_bss_0030D180;
    for (i = 0; i < 8; i++, s1 += 0x82) {
        cnt = (u16 *)(s1 + 0x408);
        if (arg0 & (1 << i)) {
            for (j = 0, fp = cnt; j < *cnt; j++, fp++) {
                id = fp[1];
                e = &glows_0030D9A0[id];
                r = e->radius + arg3[3];
                if (Vec_DistSq(e->regs[sfx_all_sbss_00201F2C].pos, arg3) < r * r) {
                    arg2[n++] = id;
                    if (n == arg1) {
                        return n;
                    }
                }
            }
        }
    }
    return n;
}

void Glow_Enable(s32 arg0) {
    Glow *t = &glows_0030D9A0[arg0];
    s32 temp_5;

    t->released = 1;
    t->used = 0;
    temp_5 = *glow_init_bss_0030D184;
    (*glow_init_bss_0030D184) += 1;
    D_0030D188[temp_5] = arg0;
    (*((s32 *)glow_init_bss_0030D180)) -= 1;
}
