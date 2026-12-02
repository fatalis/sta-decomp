#include "game/texture.h"
#include "common.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/fx.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"

FxStripCache vibration_bss_003174F0;
Texture *fx_sbss_00201FA0;
s32 fx_sbss_00201F9C;
s32 fx_sbss_00201F98;
FxStrip *fx_sbss_00201F94;

FxParticle *Fx_GetParent(FxParticle *o) {
    u16 i;

    i = o->parent;
    if (i == 0xFFFF) {
        return NULL;
    }
    return &sfx_system_sbss_00201FC0[i];
}

static inline FxParticle *get(u16 id) {
    if (id == 0xFFFF) {
        return 0;
    }
    return &sfx_system_sbss_00201FC0[id];
}

void Fx_GetWorldMatrix(FxParticle *o, Mtx *out) {
    Vec v;
    Mtx r;
    Mtx p;
    FxParticle *q;

    sceVu0CopyMatrix(out, &o->m);
    sceVu0CopyVector(&out->m[3], &o->pos);
    out->m[3].w = 1.0f;
    if (o->angle != 0.0f) {
        sceVu0CopyVector(&v, o->unk_30);
        v.w = 0.0f;
        Mtx_AxisAngle(&r, &v, o->angle);
        sceVu0MulMatrix(out, out, &r);
    }
    if (o->local) {
        q = get(o->parent);
        if (q != 0) {
            Fx_GetWorldMatrix(q, &p);
        } else {
            sceVu0CopyMatrix(&p, &o->inst->m);
        }
        sceVu0MulMatrix(out, &p, out);
    }
}

static inline FxParticle *parent(FxParticle *o) {
    u16 i = o->parent;

    if (i == 0xFFFF) {
        return 0;
    }
    return &sfx_system_sbss_00201FC0[i];
}

static inline void G(FxParticle *o, Vec *out) {
    FxParticle *p;
    Vec v;
    Mtx m4;

    p = Fx_GetParent(o);
    if (o->local && p) {
        Fx_GetWorldMatrix(p, &m4);
        Fx_GetWorldPos(p, &v);
        sceVu0ApplyMatrix(out, &m4, &o->vel);
        sceVu0AddVector(out, out, &v);
    } else {
        sceVu0CopyVector(out, &o->vel);
    }
}

void Fx_GetWorldPos(FxParticle *o, Vec *out) {
    FxParticle *p3;
    FxParticle *p1;
    FxParticle *p2;
    Vec w;
    Mtx m1;
    Vec u;
    Mtx m2;
    Vec t;
    Mtx m3;

    p1 = parent(o);
    if (o->local && p1) {
        Fx_GetWorldMatrix(p1, &m1);
        p2 = parent(p1);
        if (p1->local && p2) {
            Fx_GetWorldMatrix(p2, &m2);
            p3 = parent(p2);
            if (p2->local && p3) {
                Fx_GetWorldMatrix(p3, &m3);
                G(p3, &t);
                sceVu0ApplyMatrix(&u, &m3, &p2->vel);
                sceVu0AddVector(&u, &u, &t);
            } else {
                sceVu0CopyVector(&u, &p2->vel);
            }
            sceVu0ApplyMatrix(&w, &m2, &p1->vel);
            sceVu0AddVector(&w, &w, &u);
        } else {
            sceVu0CopyVector(&w, &p1->vel);
        }
        sceVu0ApplyMatrix(out, &m1, &o->vel);
        sceVu0AddVector(out, out, &w);
    } else {
        sceVu0CopyVector(out, &o->vel);
    }
}

static inline FxStrip *find(s32 id) {
    u32 i;

    for (i = 0; i < vibration_bss_003174F0.count[sfx_all_sbss_00201F2C]; i++) {
        if (vibration_bss_003174F0.strips[sfx_all_sbss_00201F2C][i].id == id) {
            return &vibration_bss_003174F0.strips[sfx_all_sbss_00201F2C][i];
        }
    }
    return 0;
}

/* Fx_DrawSprites reaches a new strip from the start of its 0x4E0-byte row in the cache
 * (the strips start 0x10 into the cache); &strips[k][n] gives other register use. */
typedef struct {
    u8 pad[0x10];
    u8 s[0x4D0];
} FxStripRow;

s32 Fx_DrawSprites(u32 a0, s32 a1_in, Vec *a2_in) {
    u8 *a1 = (u8 *)a1_in;
    s32 a2 = (s32)a2_in;
    s32 id;
    FxStrip *e;
    FxStripRow *r;
    Qword *p;

    id = (s32)Fx_HashKey(a0, a1, a2);
    e = find(id);
    if (e) {
        if (fx_sbss_00201F94 != e) {
            Qword q;

            p = (Qword *)GsPkt_Alloc(1);
            q.q = 0;
            q.w[0] = 0x50000000;
            q.w[1] = (u32)((u8 *)e + 0x20);
            *p = q;
            fx_sbss_00201F9C++;
        }
    } else {
        Qword q;
        union {
            u32 w;
            u8 b[4];
        } col;

        col.w = a0;
        r = &((FxStripRow(*)[64]) &
                vibration_bss_003174F0)[sfx_all_sbss_00201F2C]
                                       [vibration_bss_003174F0.count[sfx_all_sbss_00201F2C]];
        e = (FxStrip *)r->s;
        ((FxStrip *)r->s)->unk_50 = ((u64)fx_sbss_00201F98 << 32) | ((u64)1 << 48);
        ((FxStrip *)r->s)->unk_4C0 = (s64)fx_sbss_00201F98 | (0x10004000 | ((u64)5 << 32));
        e->color[0] = col.b[0] / 9.0f;
        e->color[1] = col.b[1] / 9.0f;
        e->color[2] = col.b[2] / 9.0f;
        e->color[3] = col.b[3] / 9.0f;
        Lightning_BuildStrip(e, e->strip, (Vec *)(a1 + 0x10), (Vec *)(a1 + 0x50), (Vec *)a2);
        vibration_bss_003174F0.count[sfx_all_sbss_00201F2C]++;
        e->id = id;
        p = (Qword *)GsPkt_Alloc(1);
        q.q = 0;
        q.w[0] = 0x50000000;
        q.w[1] = (u32)((u8 *)e + 0x20);
        *p = q;
        fx_sbss_00201F9C++;
    }
    fx_sbss_00201F94 = e;
    return 1;
}

void Fx_ResetSpriteCount(void) {
    fx_sbss_00201F94 = 0;
}

void Fx_FreeSpriteBuffer(void) {
    Tex_Release(fx_sbss_00201FA0);
    fx_sbss_00201FA0 = NULL;
}

void Fx_BeginFrame(void) {
    ((s32 *)&vibration_bss_003174F0)[sfx_all_sbss_00201F2C] = 0;
    fx_sbss_00201F94 = 0;
    fx_sbss_00201F9C = 0;
    fx_sbss_00201FA0 = Tex_Resident(4, 0, 0);
    fx_sbss_00201F98 = fx_sbss_00201FA0->vram_base;
}
