#include "actor.h"
#include "game/math.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "sdk/libvu0.h"
#include "game/map_object.h"
#include "game/model.h"
#include "game/entity.h"

extern Actor *player_sbss_002022E4;

static inline MdlFrame *Sfx_PrimFrameInline(FxPrim *prim) {
    if (prim) {
        return Mdl_GetFrameData(prim->inst);
    }
    return 0;
}

void Sfx_DrawMesh(FxInstance *inst, FxNode *node, FxEmitter *emitter, FxDraw *draw) {
    u16 idx;
    s32 i;
    FxPrim *prims;
    FxParticle *part;
    FxPrim *prim;
    MdlFrame *frame;
    f32 level;
    f32 fog_near, fog_far, fade_near, fade_far;
    MdlDrawMode mode;
    Vec center;
    MdlLights lights;
    Vec pos;
    Qword tag;
    Mtx world;
    Mtx scale_mtx;
    Qword *pkt;
    f32 dist, fog_t, fog_vis;

    idx = node->head;
    if (emitter->life.v == 0.0f && !inst->enabled) {
        return;
    }
    goto cond;
body: {
    i = idx;
    prims = fx_prims[i];
    part = &fx_particles[i];
    prim = prims + gs_dbuff_index;
    frame = Sfx_PrimFrameInline(prims);
    if (frame && prims->inst && prim->inst && frame && prims->b10) {
        mode.w = draw->mode.w;
        if (mode.depth_sort) {
            sceVu0AddVector(&center, *(*prims->inst)->res, &frame->bones[0].m.m[3]);
            Mdl_SetLayerForBounds(&center, mode, 5);
        }
        GsPkt_BeginAD();
        GsPkt_SetReg(0, 0x5D);
        GsPkt_SetReg(0x1B, 0x58);
        GsPkt_SetReg(0x1A, 0);
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_SetReg(0x49, 0);
        GsPkt_Flush();
        level = u2f(prim->a) / 127.0f;
        if (!emitter->no_fog) {
            MapFog *r;

            pos.x = prim->x;
            pos.y = prim->y;
            pos.z = prim->z;
            pos.w = 1.0f;
            r = Map_GetDefaultFog();
            fog_near = r->range.x;
            fog_far = r->range.y;
            fade_near = r->range.z;
            fade_far = r->range.w;
            dist = Vec_Distance((player_sbss_002022E4 != 0 && player_sbss_002022E4->body != 0)
                                        ? &player_sbss_002022E4->body->ctl.pos
                                        : &vec_origin,
                    &pos);
            fog_t = (dist - fog_near) / (fog_far - fog_near);
            if (1.0f < fog_t) {
                fog_t = 1.0f;
            }
            if (0.0f < fog_t) {
                fog_vis = fade_far - fade_near;
                fog_vis = fade_near + fog_t * fog_vis;
                fog_vis = 1.0f - fog_vis;
            } else {
                fog_vis = 1.0f;
            }
            level *= 0.05f + fog_vis;
        }
        if (1.0f < level) {
            level = 1.0f;
        }
        lights.amb[0] = 0.0f;
        lights.amb[1] = 0.0f;
        lights.amb[2] = level;
        lights.amb[3] = 0.0f;
        sceVu0CopyVector(lights.dir[0], &axis_x);
        sceVu0CopyVector(lights.dir[1], &axis_y);
        sceVu0CopyVector(lights.dir[2], &axis_z);
        sceVu0CopyVector(lights.dir[3], &vec_zero);
        sceVu0CopyVector(lights.col[0], &vec_zero);
        sceVu0CopyVector(lights.col[1], &vec_zero);
        sceVu0CopyVector(lights.col[2], &vec_zero);
        sceVu0CopyVector(lights.col[3], &vec_zero);
        lights.unk_90[0] = 1.0f;
        lights.unk_90[1] = 1.0f;
        lights.unk_90[2] = 1.0f;
        lights.unk_90[3] = 1.0f;
        frame->lights = lights;
        pkt = (Qword *)GsPkt_Alloc(2);
        tag.q = 0;
        tag.w[0] = 0x10000001;
        tag.w[1] = 0;
        tag.w[3] = 0x6C010056;
        pkt[0].q = tag.q;
        tag.w[0] = 4096.0f * u2f(prim->r);
        tag.w[1] = 4096.0f * u2f(prim->g);
        tag.w[2] = 4096.0f * u2f(prim->b);
        tag.w[3] = 4096.0f * u2f(prim->a);
        pkt[1].q = tag.q;
        GsPkt_Commit();
        if (prims->inst && (*(*prims->inst)->res)->motion_count) {
            Mdl_AnimateWrap(*prims->inst, 0, 0.033333335f * part->frame);
        }
        sceVu0UnitMatrix(&scale_mtx);
        scale_mtx.m[0].x = part->scale.x * inst->scale;
        scale_mtx.m[1].y = part->scale.y * inst->scale;
        scale_mtx.m[2].z = part->scale.z * inst->scale;
        Fx_GetWorldMatrix(part, &world);
        sceVu0MulMatrix(&world, &world, &scale_mtx);
        Mdl_UpdateBoneMatricesCur(*prims->inst, &world);
        Mdl_DrawLitWrap(frame, NULL, &(*(*prims->inst)->res)->center, &frame->bones[0].m, 0, 0);
        Mdl_DrawMeshesB(*(*prims->inst)->res, *prims->inst, frame, draw->mode);
        GsPkt_CloseChain();
    }
    idx = fx_links[i].sibling;
}
cond:
    if (idx != 0xFFFF) {
        goto body;
    }
    Gfx_ResetBlendState();
}
