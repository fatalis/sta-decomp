#include "game/math.h"
#include "game/map.h"
#include "actor.h"
#include "common.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/core.h"
#include "game/fx.h"
#include "sdk/libvu0.h"
#include "sdk/stdio.h"
#include "game/model.h"
#include "game/player.h"
#include "game/entity.h"

/* Fx_CopyLastFramePrims copies a draw record as twelve floats (lwc1/swc1); an FxPrim copy is lq/sq. */
typedef struct {
    f32 v[12];
} FxPrimWords;

static s32 Sfx_StepInstance(FxInstance *inst, f32 dt);
static void Sfx_ResetTree(FxInstance *inst, FxNode *node);

void Sfx_DrawAll(void) {
    s32 i;
    s32 j;
    s32 saved;
    FxInstance *inst;
    u16 idx;

    if (fx_freeze == 1) {
        saved = gs_dbuff_index;
        gs_dbuff_index = fx_freeze_buf;
    } else if (fx_freeze == 2) {
        if (gs_dbuff_index == !(fx_freeze_buf != 0)) {
            return;
        }
    }
    game_settings.drawing_effects = 1;
    Sfx_SortByDepth(fx_sorted_head);
    for (idx = fx_sorted_head; idx != 0xFFFF; idx = fx_links[idx].next) {
        volatile FxParticle *part = &fx_particles[idx];
        FxEmitter *emitter = part->inst->emitters[part->node];
        FxDraw *draw = &emitter->draw;
        FxInstance *part_inst = part->inst;

        if (part_inst->h1 && part_inst->in_range) {
            switch (draw->type) {
            case 0:
            case 1:
                Sfx_DrawBillboard(part_inst, &part_inst->nodes[part->node], emitter, draw);
                break;
            case 2:
                Sfx_DrawMesh(part_inst, &part_inst->nodes[part->node], emitter, draw);
                break;
            }
        }
    }
    for (i = 0, inst = sfx_instances; i < 0x100; i++, inst++) {
        if (inst->h0 && !inst->h4) {
            GsPkt_CloseChain();
            if (inst->header->b3) {
                GsPkt_SetLayer(5, 0);
            } else {
                GsPkt_SetLayerB(5, 0);
            }
            for (j = 1; j < inst->node_count; j++) {
                FxNode *node = &inst->nodes[j];
                FxEmitter *emitter = inst->emitters[j];
                FxDraw *draw = &emitter->draw;

                if (inst->h1 && inst->in_range && !draw->mode.depth_sort) {
                    switch (draw->type) {
                    case 0:
                    case 1:
                        Sfx_DrawBillboard(inst, node, emitter, draw);
                        break;
                    case 2:
                        Sfx_DrawMesh(inst, node, emitter, draw);
                        break;
                    }
                }
            }
            GsPkt_EndLayer();
        }
    }
    game_settings.drawing_effects = 0;
    if (fx_freeze == 1) {
        gs_dbuff_index = saved;
    }
}

s32 Fx_EndParticle(u16 id, FxParticle *part, FxPrim *prim) {
    f32 pos[4];
    f32 mtx[16];
    FxEmitter *emitter;
    FxNode *node;
    FxPrim *prims;

    emitter = part->inst->emitters[part->node];
    prim->b11 = 0;
    if (emitter->draw.type == 2) {
        fx_prims[id][0].b10 = 0;
        fx_model_count--;
    }
    if (part->dead) {
        part->active = 0;
        part->b1 = 0;
        part->dead = 0;
        node = &part->inst->nodes[part->node];
        node->count--;
        if (id == node->head) {
            node->head = (*(FxLink **)&fx_links)[node->head].sibling;
        }
        Fx_FreeParticle(node->head, id, emitter->draw.mode.depth_sort);
        return 0;
    }
    FxTable_CallEnd(emitter->proc, part);
    if (part->sound != -1) {
        if (part->local) {
            Fx_GetWorldMatrix(part, mtx);
            sceVu0CopyVector(pos, &mtx[12]);
        } else {
            sceVu0CopyVector(pos, part);
        }
        SndCh_SetPositionStatic(part->sound, pos);
        SndCh_Stop(part->sound);
    }
    Attack_TriggerSfxEvent(part, 1);
    part->dead = 1;
    part->life = (u32)(part->b1 = 0);
    if (emitter->draw.type == 2) {
        prims = fx_prims[id];
        if (prims->inst) {
            Mdl_DestroyInstance(&sfx_mdl_pool, prims->inst);
            prims->inst = NULL;
        }
    }
    return 1;
}

static inline s32 Sfx_HasLiveParticles(FxInstance *inst) {
    u32 n;
    u32 j;
    s32 found = 0;

    n = inst->node_count;
    for (j = 1; j < n; j++) {
        if (0 < inst->nodes[j].count) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline void Sfx_RelocEmitters(FxInstance *inst) {
    if (inst != NULL) {
        s32 n;
        s8 *base;
        s32 j;

        n = inst->node_count;
        base = (s8 *)inst->file->addr + inst->offset;
        for (j = 0; j < n; j++) {
            inst->emitters[j] = (FxEmitter *)(base + inst->nodes[j].off);
        }
    }
}

s32 Sfx_UpdateInstances(f32 dt) {
    s32 i;
    s32 count;
    FxInstance *inst;
    s32 in_range;
    f32 dist;
    f32 range;
    Mtx local;
    Mtx view;

    count = 0;
    for (i = 0, inst = sfx_instances; i < 0x100; i++, inst++) {
        if (!inst->h0) {
            continue;
        }
        count++;
        if (inst->on_camera) {
            inst->in_range = 1;
        } else {
            if (sfx_range_cull == 0) {
                in_range = 1;
            } else {
                dist = Vec_Distance(
                        &inst->m.m[3], (player_actor != NULL && player_actor->body != NULL)
                                               ? &player_actor->body->ctl.pos
                                               : &vec_origin);
                if (player_map_area != NULL && (*player_map_area)->sys != NULL) {
                    range = u2f((*player_map_area)->sys->fog_scale);
                } else {
                    range = 0.0f;
                }
                in_range = dist < range;
            }
            inst->in_range = in_range;
        }
        if (inst->on_camera) {
            sceVu0CopyMatrix(&local, &mtx_identity);
            local.m[3].x = inst->emitters[0]->start_vel.v[0];
            local.m[3].y = inst->emitters[0]->start_vel.v[1];
            local.m[3].z = inst->emitters[0]->start_vel.v[2];
            *(s32 *)&local.m[3].w = 0;
            local.m[3].w = 1.0f;
            Camera_Update(&view);
            sceVu0InversMatrix(&view, &view);
            sceVu0MulMatrix(inst, &view, &local);
        }
        if (inst->h3) {
            if (!Sfx_HasLiveParticles(inst)) {
                Sfx_Free(inst);
            }
        } else {
            Sfx_RelocEmitters(inst);
            if (Sfx_StepInstance(inst, dt)) {
                inst->h3 = 1;
            }
            sceVu0CopyVector(&inst->unk_EC0, &inst->m.m[3]);
        }
    }
    return count;
}

void Sfx_UpdateAll(f32 dt) {
    u16 i;
    u16 idx;
    u16 next;
    FxParticle *part;
    FxPrim *prim;
    s32 ended;

    if (fx_freeze == 1) {
        return;
    }
    sfx_live_count = Sfx_UpdateInstances(dt);
    {
        u16 heads[2] = { 0 };

        heads[0] = fx_live_head;
        heads[1] = fx_sorted_head;
        for (i = 0; i < 2; i++) {
            idx = heads[i];
            while (idx != 0xFFFF) {
                part = &fx_particles[idx];
                next = fx_links[idx].next;
                if (part->active) {
                    prim = &fx_prims[idx][gs_dbuff_index];
                    if (part->inst->released || part->dead) {
                        ended = 1;
                        prim->b11 = 0;
                    } else {
                        if (prim->c1) {
                            prim->b11 = 1;
                            prim->c1 = 0;
                        }
                        ended = Fx_UpdateParticle(part, prim, dt);
                    }
                    if (ended) {
                        Fx_EndParticle(idx, part, prim);
                    }
                }
                idx = next;
            }
        }
    }
    GlowFx_Update(dt);
    if (fx_freeze == 2 && fx_freeze_buf == gs_dbuff_index) {
        fx_freeze = 1;
    }
}

void Fx_CopyLastFramePrims(void) {
    u16 heads[2] = { 0 };
    s32 i;
    s32 idx;
    s32 next;

    heads[0] = fx_live_head;
    heads[1] = fx_sorted_head;
    for (i = 0; i < 2; i++) {
        idx = heads[i];
        while (idx != 0xFFFF) {
            next = fx_links[idx].next;
            if (fx_particles[idx].active) {
                *(FxPrimWords *)&fx_prims[idx][gs_dbuff_index] =
                        *(FxPrimWords *)&fx_prims[idx][!(gs_dbuff_index != 0)];
            }
            idx = next;
        }
    }
}

void Sfx_CompactPool(void) {
    Pool_Compact(&sfx_pool);
}

void Sfx_PlanCompactPool(void) {
    Pool_PlanCompact(&sfx_pool, -1U);
}

static s32 Sfx_StepInstance(FxInstance *inst, f32 dt) {
    FxHeader *header;
    f32 period;

    header = inst->header;
    period = 0.033333335f * u2f(header->period);
    if (header == NULL) {
        return 0;
    }
    if (inst->stop) {
        return 0;
    }
    if (period < inst->time + dt) {
        if (!(header->flags & 1)) {
            inst->time = period;
            return 1;
        }
        inst->time = 0.0f;
        Sfx_ResetTree(inst, inst->nodes);
    }
    if (inst->enabled && inst->in_range && inst->nodes[0].child != 0) {
        Fx_EmitNodes(inst, inst->nodes[0].child, dt);
    }
    if (inst->enabled) {
        inst->time += dt;
    }
    return 0;
}

static inline void Sfx_ResetTreeInlineB(FxInstance *inst, FxNode *node) {
    node->emitted = 0.0f;
    if (node->child) {
        Sfx_ResetTree(inst, &inst->nodes[node->child]);
    }
    if (node->next) {
        Sfx_ResetTree(inst, &inst->nodes[node->next]);
    }
}

static inline void Sfx_ResetTreeInline(FxInstance *inst, FxNode *node) {
    node->emitted = 0.0f;
    if (node->child) {
        Sfx_ResetTreeInlineB(inst, &inst->nodes[node->child]);
    }
    if (node->next) {
        Sfx_ResetTreeInlineB(inst, &inst->nodes[node->next]);
    }
}

static void Sfx_ResetTree(FxInstance *inst, FxNode *node) {
    node->emitted = 0.0f;
    if (node->child) {
        Sfx_ResetTreeInline(inst, &inst->nodes[node->child]);
    }
    if (node->next) {
        Sfx_ResetTreeInline(inst, &inst->nodes[node->next]);
    }
}

FxInstance *Sfx_Spawn(s32 id, s32 disabled, s32 on_camera, s32 flag6) {
    if (id == 0) {
        return NULL;
    }
    return Sfx_Create(sfx_system_file, sfx_system_offsets[id], sfx_system_models, disabled,
            on_camera, flag6, id);
}

s32 Sfx_IsLoaded(s32 id) {
    return sfx_system_offsets[id] != 0;
}

FxInstance *Sfx_SpawnFromStam(
        s32 id, MemPoolBlock *file, MdlRes ***models, s32 disabled, s32 on_camera, s32 flag6) {
    StamChunk *list;
    StamChunk *chunk;
    u32 i;
    s8 msg[256];

    list = Stam_FindChunk((StamChunk *)file->addr, sfx_tag_list);
    if (id == 0) {
        return NULL;
    }
    if (list == NULL) {
        return NULL;
    }
    chunk = (StamChunk *)((s8 *)list + list->child_offset);
    for (i = 0; i < list->child_count; i++) {
        if (chunk->tag == sfx_tag_effect && chunk->block.count == id) {
            return Sfx_Create(
                    file, (u8 *)chunk - file->addr, models, disabled, on_camera, flag6, id);
        }
        chunk = (StamChunk *)((s8 *)chunk + chunk->size);
    }
    sprintf(msg, "SFX(%d) not found from STAM", id);
    return NULL;
}

void Sfx_FreeStam(MdlRes ***models, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        if (models[i]) {
            Mdl_Free(&sfx_mdl_pool, models[i]);
            models[i] = NULL;
        }
    }
}

s32 Sfx_LoadStam(MemPoolBlock *file, MdlRes ***models, u32 n) {
    StamChunk *list;
    s32 count;
    StamChunk *chunk;
    u32 i;
    MdlRes **model;

    list = Stam_FindChunk((StamChunk *)file->addr, sfx_chunk_tag);
    for (i = 0; i < n; i++) {
        models[i] = NULL;
    }
    if (list == NULL) {
        return 0;
    }
    count = 0;
    chunk = (StamChunk *)((s8 *)list + list->child_offset);
    for (i = 0; i < list->child_count; i++) {
        if (chunk->tag ==
                ("STAM"[0] | (("STAM")[1] << 8) | (("STAM")[2] << 16) | (("STAM")[3] << 24))) {
            model = Mdl_LoadChunk(&sfx_mdl_pool, file, chunk);
            (*model)->ref_count++;
            *models++ = model;
            count++;
        }
        chunk = (StamChunk *)((s8 *)chunk + chunk->size);
    }
    return count;
}

MdlPool sfx_mdl_pool;
s32 sfx_range_cull = 1;
/* Declared top down: CodeWarrior emits .sbss in reverse. */
s32 fx_freeze_buf;
u8 fx_freeze;
u16 fx_model_count;
u16 fx_free_count;
FxLink *fx_links;

FxPrim (*fx_prims)[2];

s32 sfx_all_sbss_00201FCC;
s32 sfx_all_sbss_00201FC8;
s32 sfx_all_sbss_00201FC4;
FxParticle *fx_particles;
s32 sfx_all_sbss_00201FBC;
s32 sfx_all_sbss_00201FB8;
s32 sfx_all_sbss_00201FB4;
s32 sfx_live_count;
