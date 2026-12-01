#include "actor.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/map_object.h"
#include "game/model.h"

extern FxLink *sfx_system_sbss_00201FD4;
extern Actor *player_sbss_002022E4;
extern s8 matrix_from_data_001F2160[];
extern Vec matrix_from_data_001F2130;
extern Vec matrix_from_data_001F2140;
extern Vec matrix_from_data_001F2150;

void Fx_GetWorldMatrix(FxParticle *, Mtx *);

static inline MdlFrame *getO(FxPrim *n) {
    if (n) {
        return Mdl_GetFrameData(n->inst);
    }
    return 0;
}

void Sfx_DrawMesh(FxInstance *e, FxNode *sub, FxEmitter *m, FxDraw *s) {
    u16 idx;
    s32 k;
    FxPrim *n;
    FxParticle *b;
    FxPrim *ns;
    MdlFrame *o;
    f32 f;
    f32 lo, hi, a, c;
    MdlDrawMode w;
    Vec v;
    MdlLights lt;
    Vec q;
    Qword tag;
    Mtx m2;
    Mtx m1;
    Qword *pk;
    f32 d, t, g;

    idx = sub->head;
    if (m->life.v == 0.0f && !e->b2) {
        return;
    }
    goto cond;
body: {
    k = idx;
    n = sfx_all_sbss_00201FD0[k];
    b = &sfx_system_sbss_00201FC0[k];
    ns = n + sfx_all_sbss_00201F2C;
    o = getO(n);
    if (o && n->inst && ns->inst && o && n->b10) {
        w.w = s->mode.w;
        if (w.depth_sort) {
            sceVu0AddVector(&v, *(*n->inst)->res, &o->bones[0].m.m[3]);
            Mdl_SetLayerForBounds(&v, w, 5);
        }
        GsPkt_BeginAD();
        GsPkt_SetReg(0, 0x5D);
        GsPkt_SetReg(0x1B, 0x58);
        GsPkt_SetReg(0x1A, 0);
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_SetReg(0x49, 0);
        GsPkt_Flush();
        f = u2f(ns->a) / 127.0f;
        if (!m->no_fog) {
            MapFog *r;

            q.x = ns->x;
            q.y = ns->y;
            q.z = ns->z;
            q.w = 1.0f;
            r = Map_GetDefaultFog();
            lo = r->range.x;
            hi = r->range.y;
            a = r->range.z;
            c = r->range.w;
            d = Vec_Distance((player_sbss_002022E4 != 0 && player_sbss_002022E4->body != 0)
                                     ? &player_sbss_002022E4->body->ctl.pos
                                     : (Vec *)matrix_from_data_001F2160,
                    &q);
            t = (d - lo) / (hi - lo);
            if (1.0f < t) {
                t = 1.0f;
            }
            if (0.0f < t) {
                g = c - a;
                g = a + t * g;
                g = 1.0f - g;
            } else {
                g = 1.0f;
            }
            f *= 0.05f + g;
        }
        if (1.0f < f) {
            f = 1.0f;
        }
        lt.amb[0] = 0.0f;
        lt.amb[1] = 0.0f;
        lt.amb[2] = f;
        lt.amb[3] = 0.0f;
        sceVu0CopyVector(lt.dir[0], &matrix_from_data_001F2130);
        sceVu0CopyVector(lt.dir[1], &matrix_from_data_001F2140);
        sceVu0CopyVector(lt.dir[2], &matrix_from_data_001F2150);
        sceVu0CopyVector(lt.dir[3], &zero_vec_003139A0);
        sceVu0CopyVector(lt.col[0], &zero_vec_003139A0);
        sceVu0CopyVector(lt.col[1], &zero_vec_003139A0);
        sceVu0CopyVector(lt.col[2], &zero_vec_003139A0);
        sceVu0CopyVector(lt.col[3], &zero_vec_003139A0);
        lt.unk_90[0] = 1.0f;
        lt.unk_90[1] = 1.0f;
        lt.unk_90[2] = 1.0f;
        lt.unk_90[3] = 1.0f;
        o->lights = lt;
        pk = (Qword *)GsPkt_Alloc(2);
        tag.q = 0;
        tag.w[0] = 0x10000001;
        tag.w[1] = 0;
        tag.w[3] = 0x6C010056;
        pk[0].q = tag.q;
        tag.w[0] = 4096.0f * u2f(ns->r);
        tag.w[1] = 4096.0f * u2f(ns->g);
        tag.w[2] = 4096.0f * u2f(ns->b);
        tag.w[3] = 4096.0f * u2f(ns->a);
        pk[1].q = tag.q;
        GsPkt_Commit();
        if (n->inst && (*(*n->inst)->res)->motion_count) {
            Mdl_AnimateWrap(*n->inst, 0, 0.033333335f * b->frame);
        }
        sceVu0UnitMatrix(&m1);
        m1.m[0].x = b->scale.x * e->scale;
        m1.m[1].y = b->scale.y * e->scale;
        m1.m[2].z = b->scale.z * e->scale;
        Fx_GetWorldMatrix(b, &m2);
        sceVu0MulMatrix(&m2, &m2, &m1);
        Mdl_UpdateBoneMatricesCur(*n->inst, &m2);
        Mdl_DrawLitWrap(o, NULL, &(*(*n->inst)->res)->center, &o->bones[0].m, 0, 0);
        Mdl_DrawMeshesB(*(*n->inst)->res, *n->inst, o, s->mode);
        GsPkt_CloseChain();
    }
    idx = sfx_system_sbss_00201FD4[k].sibling;
}
cond:
    if (idx != 0xFFFF) {
        goto body;
    }
    Gfx_ResetBlendState();
}
