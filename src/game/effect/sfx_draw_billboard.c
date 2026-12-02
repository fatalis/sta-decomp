#include "actor.h"
#include "game/math.h"
#include "game/fx.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "game/map_object.h"
#include "game/entity.h"

void Sfx_DrawBillboard(FxInstance *inst, FxNode *node, FxEmitter *emitter, FxDraw *draw) {
    Vec pos;
    Qword tag;
    u64 test;
    u64 zbuf;
    u8 alpha_a;
    u8 alpha_b;
    s32 hidden;
    u8 alpha_d;
    u8 alpha_c;
    u8 alpha_fix;
    u8 pabe;
    u8 ztst;
    u16 idx;
    FxParticle *part;
    FxPrim *prims;
    FxPrim *prim;
    u8 *alpha_out;
    MapFog *fog;
    f32 fog_near;
    f32 fog_far;
    f32 fade_near;
    f32 fade_far;
    f32 f;
    f32 fog_vis;
    void *eye;
    s32 has_body;
    s32 raised;
    s32 ofs;

    if (draw->type == 1 && node->tex) {
        Tex_Bind(node->tex);
        GsPkt_CloseChain();
    }
    hidden = 0;
    if (emitter->life.v == 0.0f && !(inst->enabled != 0) != 0) {
        hidden = 1;
    }
    ztst = draw->mode.no_depth_test ? 1 : 3;
    test = ((u64)ztst << 17) | 0x11011;
    zbuf = ((u64)draw->mode.no_depth_write << 32) | 0x3A000118;
    alpha_a = draw->alpha_a;
    alpha_b = draw->alpha_b;
    alpha_c = draw->alpha_c;
    alpha_d = draw->alpha_d;
    alpha_fix = draw->alpha_fix;
    pabe = draw->pabe;
    if (hidden) {
        alpha_c = 2;
        alpha_fix = 0;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4E, zbuf);
    GsPkt_SetReg(0x47, test);
    GsPkt_SetReg(0x42, (u64)alpha_a | ((u64)alpha_b << 2) | ((u64)alpha_c << 4) |
                               ((u64)alpha_d << 6) | ((u64)alpha_fix << 32));
    GsPkt_SetReg(0x49, pabe);
    GsPkt_Flush();
    for (idx = node->head; idx != 0xFFFF; idx = fx_links[idx].sibling) {
        part = &fx_particles[idx];
        prims = fx_prims[idx];
        if (!emitter->no_fog) {
            alpha_out = &prims[gs_dbuff_index].a;
            pos.x = prims[gs_dbuff_index].x;
            pos.y = prims[gs_dbuff_index].y;
            pos.z = prims[gs_dbuff_index].z;
            pos.w = 1.0f;
            fog = Map_GetDefaultFog();
            fog_near = fog->range.x;
            fog_far = fog->range.y;
            fade_near = fog->range.z;
            fade_far = fog->range.w;
            has_body = 0;
            if (player_sbss_002022E4 && player_sbss_002022E4->body) {
                has_body = 1;
            }
            if (has_body) {
                eye = &player_sbss_002022E4->body->ctl.pos;
            } else {
                eye = &vec_origin;
            }
            f = (Vec_Distance(eye, &pos) - fog_near) / (fog_far - fog_near);
            if (1.0f < f) {
                f = 1.0f;
            }
            if (0.0f < f) {
                f = fade_near + f * (fade_far - fade_near);
                fog_vis = 1.0f - f;
            } else {
                fog_vis = 1.0f;
            }
            if (fog_vis < 0.05f) {
                fog_vis = 0.05f;
            }
            *alpha_out = inst->alpha * (part->color.w * inst->header->values[4].v);
            *alpha_out = u2fScale(*alpha_out, fog_vis);
        }
        raised = emitter->b7;
        ofs = sfx_draw_billboard_sbss_00201F40;
        prim = &prims[gs_dbuff_index];
        {
            Qword *q = (Qword *)GsPkt_Alloc(6);

            tag.q = 0;
            tag.w[0] = 0x10000001;
            tag.w[3] = 0x6C018000;
            q[0] = tag;
            f = 0.0f;
            tag.f[0] = f;
            tag.f[1] = f;
            f = raised ? 200.0f : f;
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
            tag.w[1] = (u32)prim;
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
