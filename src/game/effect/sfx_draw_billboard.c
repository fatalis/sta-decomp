#include "actor.h"
#include "game/fx.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "game/map_object.h"

extern s32 sfx_all_sbss_00201F2C;
extern s32 sfx_draw_billboard_sbss_00201F40;
extern FxLink *sfx_system_sbss_00201FD4;
extern f32 matrix_from_data_001F2160[0x4];

f32 Vec_Distance(Vec *, Vec *);

void Sfx_DrawBillboard(FxInstance *e, FxNode *sub, FxEmitter *m, FxDraw *s) {
    Vec t;
    Qword tag;
    u64 tes;
    u64 tst;
    u8 ca;
    u8 b;
    s32 alt;
    u8 d;
    u8 cc;
    u8 fix;
    u8 th;
    u8 ab;
    u16 idx;
    FxParticle *bp;
    FxPrim *cp;
    FxPrim *c;
    u8 *pa;
    MapFog *r;
    f32 lo;
    f32 hi;
    f32 a0;
    f32 a1;
    f32 f;
    f32 g;
    void *ap;
    s32 ok;
    s32 fl;
    s32 ofs;

    if (s->type == 1 && sub->tex) {
        Tex_Bind(sub->tex);
        GsPkt_CloseChain();
    }
    alt = 0;
    if (m->life.v == 0.0f && !(e->b2 != 0) != 0) {
        alt = 1;
    }
    ab = s->mode.no_depth_test ? 1 : 3;
    tes = ((u64)ab << 17) | 0x11011;
    tst = ((u64)s->mode.no_depth_write << 32) | 0x3A000118;
    ca = s->alpha_a;
    b = s->alpha_b;
    cc = s->alpha_c;
    d = s->alpha_d;
    fix = s->alpha_fix;
    th = s->pabe;
    if (alt) {
        cc = 2;
        fix = 0;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4E, tst);
    GsPkt_SetReg(0x47, tes);
    GsPkt_SetReg(0x42, (u64)ca | ((u64)b << 2) | ((u64)cc << 4) | ((u64)d << 6) | ((u64)fix << 32));
    GsPkt_SetReg(0x49, th);
    GsPkt_Flush();
    for (idx = sub->head; idx != 0xFFFF; idx = sfx_system_sbss_00201FD4[idx].sibling) {
        bp = &sfx_system_sbss_00201FC0[idx];
        cp = sfx_all_sbss_00201FD0[idx];
        if (!m->no_fog) {
            pa = &cp[sfx_all_sbss_00201F2C].a;
            t.x = cp[sfx_all_sbss_00201F2C].x;
            t.y = cp[sfx_all_sbss_00201F2C].y;
            t.z = cp[sfx_all_sbss_00201F2C].z;
            t.w = 1.0f;
            r = Map_GetDefaultFog();
            lo = r->range.x;
            hi = r->range.y;
            a0 = r->range.z;
            a1 = r->range.w;
            ok = 0;
            if (player_sbss_002022E4 && player_sbss_002022E4->body) {
                ok = 1;
            }
            if (ok) {
                ap = &player_sbss_002022E4->body->ctl.pos;
            } else {
                ap = matrix_from_data_001F2160;
            }
            f = (Vec_Distance(ap, &t) - lo) / (hi - lo);
            if (1.0f < f) {
                f = 1.0f;
            }
            if (0.0f < f) {
                f = a0 + f * (a1 - a0);
                g = 1.0f - f;
            } else {
                g = 1.0f;
            }
            if (g < 0.05f) {
                g = 0.05f;
            }
            *pa = e->alpha * (bp->color.w * e->header->values[4].v);
            *pa = u2fScale(*pa, g);
        }
        fl = m->b7;
        ofs = sfx_draw_billboard_sbss_00201F40;
        c = &cp[sfx_all_sbss_00201F2C];
        {
            Qword *q = (Qword *)GsPkt_Alloc(6);

            tag.q = 0;
            tag.w[0] = 0x10000001;
            tag.w[3] = 0x6C018000;
            q[0] = tag;
            f = 0.0f;
            tag.f[0] = f;
            tag.f[1] = f;
            f = fl ? 200.0f : f;
            tag.f[2] = f;
            tag.w[3] = 0;
            q[1] = tag;
            tag.q = 0;
            tag.w[0] = 0x10000001;
            tag.w[3] = 0x6C01C001;
            q[2] = tag;
            tag.q = 0;
            tag.d[0] = ((u64)0xA0000000 << 32) | 0x8001;
            tag.d[1] = ((u64)0x43 << 32) | 0x434343E0;
            q[3] = tag;
            tag.q = 0;
            tag.w[0] = 0x30000003;
            tag.w[1] = (u32)c;
            tag.w[3] = 0x6C03C002;
            q[4] = tag;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            tag.w[2] = ofs | 0x15000000;
            tag.w[3] = 0x11000000;
            q[5] = tag;
        }
        GsPkt_CloseChain();
    }
    Gfx_ResetBlendState();
}
