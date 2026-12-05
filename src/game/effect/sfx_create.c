#include "game/math.h"
#include "sdk/string.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "game/effect.h"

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

static inline u32 Sfx_PackRgba(u32 r, u32 g, u32 b, u32 a) {
    return (a << 24) | (b << 16) | (g << 8) | r;
}

/* volatile: retail reloads every member read through this pointer. */
static inline void Sfx_SetPrimUv(FxPrim *prim, const volatile FxDraw *draw) {
    u16 u0;
    u16 v0;
    u16 u1;
    u16 v1;

    u0 = draw->uv.u0;
    u1 = draw->uv.u1;
    v1 = draw->uv.v1;
    v0 = draw->uv.v0;
    prim->uv.x = u0;
    prim->uv.y = v0;
    prim->uv.z = u1;
    prim->uv.w = v1;
}

static inline void Sfx_BindNodeTexture(FxInstance *inst, FxNode *node, FxDraw *draw, FxPrim *prim) {
    s32 textured = 0;

    if (draw->type == 1) {
        Texture *found = NULL;

        if (inst->textures != NULL) {
            found = Tex_Find(draw->tex, inst->textures);
        }

        if (found == NULL) {
            found = Tex_FindByHash(draw->tex);
        }

        node->tex = found;
        Sfx_SetPrimUv(prim, draw);
        textured = 1;
    }

    prim->prim = ((u64)textured << 4) | 0x148;
    node->prim = *prim;
}

static inline FxInstance *Sfx_AllocInstance(void) {
    u32 i;
    FxInstance *inst;

    for (i = 0; i < FX_INSTANCE_MAX; i++) {
        inst = &sfx_instances[i];
        if (!inst->h0) {
            inst->flags = 0;
            inst->h0 = 1;
            inst->h1 = 1;
            inst->g0 = 1;
            break;
        }
    }

    if (i == FX_INSTANCE_MAX) {
        inst = NULL;
    }

    return inst;
}

FxInstance *Sfx_Create(MemPoolBlock *file, s32 offset, MdlRes ***models, s32 disabled,
        s32 on_camera, s32 flag6, u16 id) {
    FxInstance *inst;
    StamChunk *chunk;
    s32 model_list, tex_archive;
    s8 node_count;
    s32 k;
    u32 color;
    FxHeader *header;
    FxEmitter *emitter;
    FxNode *node;
    FxDraw *draw;
    FxPrim prim;

    inst = Sfx_AllocInstance();
    chunk = Stam_FindChunk((StamChunk *)(file->addr + offset), sfx_tag_effect);
    model_list = (sptr)Stam_FindChunk((StamChunk *)file->addr, sfx_chunk_tag);
    tex_archive = (sptr)Stam_FindChunk((StamChunk *)file->addr, tex_chunk_tag);
    if (chunk == NULL) {
        return NULL;
    }

    if (inst == NULL) {
        return NULL;
    }

    memset(inst, 0, sizeof(*inst));
    inst->time = 0.0f;
    inst->unk_178 = 1.0f;
    inst->file = file;
    inst->offset = offset;
    inst->h0 = 1;
    inst->h1 = 1;
    inst->h2 = !(disabled != 0);
    inst->on_camera = on_camera;
    inst->h6 = flag6;
    inst->g0 = 1;
    inst->g2 = id;
    for (k = 0; k < 24; k++) {
        inst->nodes[k].head = 0xFFFF;
    }

    if (tex_archive != 0) {
        inst->textures = file;
    }

    if (model_list != 0) {
        inst->unk_E78 = model_list - (sptr)inst->file;
    }

    sceVu0CopyMatrix((Mtx *)inst, &mtx_identity);
    memset(&inst->attack, 0, sizeof(inst->attack));
    inst->alpha = 1.0f;
    inst->scale = 1.0f;
    inst->rate_scale = 1.0f;
    node_count = Sfx_BuildNodeTree(file->addr + offset, chunk, 0, inst->nodes);
    inst->node_count = node_count;
    Sfx_RelocEmitters(inst);
    header = inst->header;
    for (k = 0; k < 6; k++) {
        inst->shape.v[k].x = header->vecs[k].v[0];
        inst->shape.v[k].y = header->vecs[k].v[1];
        inst->shape.v[k].z = header->vecs[k].v[2];
        inst->shape.v[k].w = 0.0f;
    }

    inst->shape.radius0 = header->values[0].v;
    inst->shape.radius1 = header->values[1].v;
    inst->shape.x70 = header->values[4].v;
    inst->shape.x74 = *(f32 *)&header->flags;
    inst->shape.x70 = header->values[4].v;
    header->b3 = 0;
    inst->on_camera = inst->on_camera | header->on_camera;
    header = inst->header;
    for (k = 1; k < node_count; k++) {
        emitter = inst->emitters[k];
        node = &inst->nodes[k];
        draw = &emitter->draw;
        node->sample.v[0].x = emitter->start_pos.v[0];
        node->sample.v[0].y = emitter->start_pos.v[1];
        node->sample.v[0].z = emitter->start_pos.v[2];
        node->sample.v[0].w = 0.0f;
        node->sample.v[1].x = emitter->start_vel.v[0];
        node->sample.v[1].y = emitter->start_vel.v[1];
        node->sample.v[1].z = emitter->start_vel.v[2];
        node->sample.v[1].w = 0.0f;
        node->sample.rate = emitter->rate.v;
        node->sample.values[0] = emitter->life.v;
        node->sample.v[1].w = emitter->spread.v;
        node->sample.values[1] = emitter->spread_exp.v;
        node->sample.values[2] = emitter->inherit_vel.v;
        color = Sfx_PackRgba(255.0f * emitter->color.v[0] / 255.0f,
                255.0f * emitter->color.v[1] / 255.0f, 255.0f * emitter->color.v[2] / 255.0f,
                255.0f * (emitter->alpha.v * header->values[4].v) / 255.0f);
        prim.x = emitter->start_pos.v[0];
        prim.y = emitter->start_pos.v[1];
        prim.z = emitter->start_pos.v[2];
        prim.rgba = color;
        switch (draw->type) {
        case 0:
        case 1:
            prim.size[0] = emitter->scale.v[0];
            prim.size[1] = emitter->scale.v[1];
            break;
        case 2:
            prim.scale[0] = (u32)(100.0f * emitter->scale.v[0]);
            prim.scale[1] = (u32)(100.0f * emitter->scale.v[1]);
            prim.scale[2] = (u32)(100.0f * emitter->scale.v[2]);
            break;
        }

        switch (draw->type) {
        case 0:
            break;
        case 1:
            Sfx_BindNodeTexture(inst, node, draw, &prim);
            break;
        case 2:
            node->model = models[draw->model];
            break;
        }
    }

    return inst;
}
