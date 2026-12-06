#include "game/gfx.h"
#include "game/effect.h"
#include "game/map_object.h"
#include "game/model.h"
#include "game/entity.h"
#include "game/player.h"

static inline void Fx_LinkSwapped(u16 left, u16 right) {
    fx_links[left].next = fx_links[right].next;
    fx_links[left].prev = right;
    fx_links[right].next = left;
}

static inline void Fx_SwapAdjacent(u16 left, u16 right) {
    if (fx_links[left].prev != 0xFFFF) {
        fx_links[fx_links[left].prev].next = right;
    }

    fx_links[right].prev = fx_links[left].prev;
    if (fx_links[right].next != 0xFFFF) {
        fx_links[fx_links[right].next].prev = left;
    }

    Fx_LinkSwapped(left, right);
}

void Sfx_SortByDepth(u16 head) {
    u16 cursor;
    s32 swapped;
    u16 left;
    u16 right;
    s32 next;
    Mtx inv_rot;
    Mtx view;
    Vec left_pos;
    Vec right_pos;

    if (head == 0xFFFF) {
        return;
    }

    Actor_BuildRotMatrix(player_actor, &inv_rot);
    sceVu0InversMatrix(&inv_rot, &inv_rot);
    sceVu0MulMatrix(&view, &proj_view_screen, &inv_rot);
    cursor = fx_sorted_head;
    do {
        swapped = 0;
        while ((next = fx_links[cursor].next) != 0xFFFF) {
            right = next;
            left = (u16)cursor;
            sceVu0CopyVector(&left_pos, &fx_particles[left].pos);
            sceVu0CopyVector(&right_pos, &fx_particles[right].pos);
            sceVu0ApplyMatrix(&left_pos, &view, &left_pos);
            sceVu0ApplyMatrix(&right_pos, &view, &right_pos);
            if (right_pos.z / right_pos.w < left_pos.z / left_pos.w) {
                if (fx_links[left].prev == 0xFFFF) {
                    fx_sorted_head = right;
                }

                Fx_SwapAdjacent((u16)left, (u16)right);
                swapped = 1;
            } else {
                cursor = right;
            }
        }
    } while (swapped);
}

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
    if (frame && prims->inst && prim->inst && frame && prims->has_instance) {
        mode.w = draw->mode.w;
        if (mode.depth_sort) {
            sceVu0AddVector(&center, &(*(*prims->inst)->res)->center, &frame->bones[0].m.m[3]);
            Mdl_SetLayerByDepth(&center, mode, 5);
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
            dist = Vec_Distance((player_actor != 0 && player_actor->body != 0)
                                        ? &player_actor->body->ctl.pos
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

        lights.amb.x = 0.0f;
        lights.amb.y = 0.0f;
        lights.amb.z = level;
        lights.amb.w = 0.0f;
        sceVu0CopyVector(&lights.dir[0], &axis_x);
        sceVu0CopyVector(&lights.dir[1], &axis_y);
        sceVu0CopyVector(&lights.dir[2], &axis_z);
        sceVu0CopyVector(&lights.dir[3], &vec_zero);
        sceVu0CopyVector(&lights.col[0], &vec_zero);
        sceVu0CopyVector(&lights.col[1], &vec_zero);
        sceVu0CopyVector(&lights.col[2], &vec_zero);
        sceVu0CopyVector(&lights.col[3], &vec_zero);
        lights.extra_col.x = 1.0f;
        lights.extra_col.y = 1.0f;
        lights.extra_col.z = 1.0f;
        lights.extra_col.w = 1.0f;
        frame->lights = lights;
        pkt = GsPkt_Alloc(2);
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
            Mdl_AnimateAll(*prims->inst, 0, 0.033333335f * part->frame);
        }

        sceVu0UnitMatrix(&scale_mtx);
        scale_mtx.m[0].x = part->scale.x * inst->scale;
        scale_mtx.m[1].y = part->scale.y * inst->scale;
        scale_mtx.m[2].z = part->scale.z * inst->scale;
        Fx_GetWorldMatrix(part, &world);
        sceVu0MulMatrix(&world, &world, &scale_mtx);
        Mdl_UpdateBoneMatricesCur(*prims->inst, &world);
        Mdl_UploadLightsCopy(
                frame, NULL, &(*(*prims->inst)->res)->center, &frame->bones[0].m, 0, 0);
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
            if (player_actor && player_actor->body) {
                has_body = 1;
            }

            if (has_body) {
                eye = &player_actor->body->ctl.pos;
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

        raised = emitter->raised;
        ofs = vu1_billboard_addr;
        prim = &prims[gs_dbuff_index];
        {
            Qword *q = GsPkt_Alloc(6);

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
            tag.w[1] = (uptr)prim;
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
