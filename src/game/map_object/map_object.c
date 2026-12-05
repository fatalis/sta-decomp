#include "game/gfx.h"
#include "game/map.h"
#include "game/model.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/map_object.h"
#include "sdk/math.h"
#include "game/player.h"
#include "game/effect.h"

const char map_stm_path_fmt[0x20] = { 0x6d, 0x61, 0x70, 0x2f, 0x6d, 0x25, 0x34, 0x2e, 0x30, 0x34,
    0x64, 0x6d, 0x2e, 0x73, 0x74, 0x6d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

MapFog map_default_fog = {
    { 0.0f, 0.0f, 0.0f, 30000.0f },
    { 0.0f, 0.0f, 0.0f, 100.0f },
    { 1000.0f, 15000.0f, 0.0f, 1.0f },
    1.0f,
    0.1f,
};

struct MdlPool *map_mdl_pool;
s32 map_object_unused_b;
s32 map_object_unused_a;
struct MemPool *map_area_pool;
s32 recenter_state;

static void Map_OnAreaLoaded(MapObjArea *area, MapObjArea **handle) {
    Vec offset;
    Vec glow_pos;
    f32 base_pos[4];
    f32 base_rot[4];
    f32 base_scale[4];
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    s32 objects;
    s32 size;
    s32 saved_buf;
    s32 buf;
    s32 i;
    s32 k;
    MdlFrame *frame;
    MapPart *part;
    s32 *glow_handle;
    MapGlow *glow;

    objects = (sptr)Map_FindChunk(
            area, (sptr)(*area->res)->file->addr, (sptr)(*area->res)->file->addr);
    Sfx_LoadStam((*area->res)->file, area->sfx_list, 0x20);
    size = (area->part_count * sizeof(MapPartState) + area->spawn_count * sizeof(MapSpawnState) +
                   area->ite_count * sizeof(MapItemState) + 15) &
           ~15;
    size = (size + area->entry_count * sizeof(MapObjState) + 15) & ~15;
    size += area->ltd_count * sizeof(MdlLights);
    size += area->animation_count * sizeof(MapObjAnimationMap) +
            (area->ltp_count * 4 + area->sfx_count * sizeof(MapSfxSlot));
    area->work = Pool_Alloc(map_area_pool, size);
    memset(*area->work, 0, size);
    Map_ResetArea(area);
    saved_buf = gs_dbuff_index;
    area->part_states[0].model = Mdl_CreateInstance(map_mdl_pool, area->res, -1, area->part_count);
    sceVu0CopyVector(&(*area->part_states[0].model)->root_offset, &area->offset);
    (*area->part_states[0].model)->b2 = 0;
    buf = 0;
    do {
        gs_dbuff_index = buf;
        frame = Mdl_GetFrameData(area->part_states[0].model);
        sceVu0CopyMatrix(&frame->bones[0].base, &mtx_identity);
        sceVu0CopyMatrix(&frame->bones[0].m, &mtx_identity);
        frame->bones[0].index = 0xFF;
        frame->kind = (*area->res)->kind;
        frame->glow_count = 0;
        for (i = 0; i < area->part_count; i++) {
            part = &area->parts[i];
            for (k = 0; k < 3; k++) {
                base_pos[k] = part->pos[k];
                base_rot[k] = FIX12_SCALE * part->rot[k];
                base_scale[k] = FIX12_SCALE * u2f(part->scale[k]);
            }

            base_pos[3] = 1.0f;
            base_rot[3] = 0.0f;
            base_scale[3] = 1.0f;
            Mtx_Compose(&frame->bones[i + 1].base, (Vec *)(base_pos), (Vec *)(base_rot),
                    (Vec *)(base_scale));
            part = &area->parts[i];
            for (k = 0; k < 3; k++) {
                pos[k] = part->pos[k];
                rot[k] = FIX12_SCALE * part->rot[k];
                scale[k] = FIX12_SCALE * u2f(part->scale[k]);
            }

            pos[3] = 1.0f;
            rot[3] = 0.0f;
            scale[3] = 1.0f;
            Mtx_Compose(&frame->bones[i + 1].m, (Vec *)(pos), (Vec *)(rot), (Vec *)(scale));
            if (area->parts[i].unk_18 == -1) {
                frame->bones[i + 1].index = 0xFF;
            } else {
                frame->bones[i + 1].index = area->parts[i].unk_18;
            }

            if (area->parts[i].coll_mesh == -1) {
                frame->bones[i + 1].coll_mesh = 0xFF;
            } else {
                frame->bones[i + 1].coll_mesh = area->parts[i].coll_mesh;
            }

            frame->bones[i + 1].parent = 0;
        }

        Mdl_UpdateBoneMatricesCur(*area->part_states[0].model, &mtx_identity);
        buf++;
    } while (buf < 2);

    for (k = 0; k < area->part_count; k++) {
        MapPartState *part_state = &area->part_states[k];

        part_state->flags.f.b0 = 1;
        part_state->flags.f.b1 = 0;
    }

    Map_InitObjects(area);
    MapObj_Create(map_mdl_pool, area, objects);
    Map_SpawnItems(area, handle);
    Map_SpawnSfx(area);
    sceVu0CopyVector(&offset, &area->offset);
    for (i = 0; i < area->ltp_count; i++) {
        glow = &area->ltp[i];
        glow_handle = &area->glows[i];
        sceVu0CopyVector(&glow_pos, &glow->pos);
        sceVu0AddVector(&glow_pos, &glow_pos, &offset);
        glow_pos.w = glow->pos.w;
        *glow_handle = Glow_Add(glow->kind, &glow_pos, &glow->color, glow_pos.w, glow->color.w);
    }

    for (i = 0; i < area->ltd_count; i++) {
        MapLightDef *light_def = &area->ltd[i];

        Light_BuildModelLights(&area->lights[i], &light_def->v[0], &light_def->v[2], &vec_zero,
                &vec_zero, &light_def->v[1], &light_def->v[3], &vec_zero, &vec_zero,
                &light_def->v[5], &light_def->v[4]);
    }

    if (area->scr_offset) {
        area->script = Pool_Alloc(map_area_pool, SCRIPT_MGR_SIZE(SCRIPT_SLOTS_MAP));
        Script_InitContext(area->script, area->file, area->scr_offset, SCRIPT_SLOTS_MAP);
        Script_SendEvent(*area->script, 0x7FFF, 0);
    }

    gs_dbuff_index = saved_buf;
    area->flags.f.b0 = 1;
    area->group = 0;
    area->group_override = -2;
}

void Map_OnAreaLoadedWrap(MapObjArea **handle) {
    Map_OnAreaLoaded(*handle, handle);
}

void Map_LoadTextures(MapObjArea **handle) {
    MdlRes *res;
    MapObjArea *area;
    MdlRes **archive;
    MemPoolBlock *ttix;

    area = *handle;
    archive = Mdl_Load(map_mdl_pool, area->file);
    area->res = archive;
    sceVu0CopyVector(&area->offset, &vec_zero);
    res = *archive;
    if (res->has_tex_dict != 0) {
        ttix = res->file;
        if (ttix != NULL) {
            Tex_RegisterTtix(ttix);
        }
    }

    Mdl_RegisterTexAnims(archive);
}

void Map_GetFile(s32 area_id, char *out_name, s32 *out_size) {
    char path[0x100];
    FileHandle *file;

    sprintf(path, map_stm_path_fmt, area_id);
    if (out_name) {
        strcpy(out_name, path);
    }

    if (out_size) {
        file = Arc_FindByHash(File_HashName(path));
        *out_size = File_GetBufSize(file);
        File_Close(file);
    }
}

static inline void Map_GetFileSizeInline(s32 area_id, s32 *out_size) {
    char path[0x100];
    FileHandle *file;

    sprintf(path, map_stm_path_fmt, area_id);
    if (out_size) {
        file = Arc_FindByHash(File_HashName(path));
        *out_size = File_GetBufSize(file);
        File_Close(file);
    }
}

MapObjArea **Map_AllocAreaBuf(s32 area_id) {
    s32 size;
    MapObjArea **handle;
    MapObjArea *area;

    Map_GetFileSizeInline(area_id, &size);
    map_alloc_area_id = area_id;
    handle = Pool_Alloc(map_area_pool, sizeof(MapObjArea));
    area = *handle;
    memset(area, 0, sizeof(*area));
    area->file = Pool_Alloc(map_area_pool, size);
    area->id = area_id;

    return handle;
}

void Map_SetupPointLights(MapObjArea *area, s32 group) {
    Vec offset;
    Vec pos;
    s32 i;
    MapPointLight *light;

    sceVu0CopyVector(&offset, &area->offset);
    PointLightGroup_Clear(group);
    for (i = 0; i < area->eff_count; i++) {
        light = &area->eff[i];
        sceVu0CopyVector(&pos, &light->pos);
        sceVu0AddVector(&pos, &pos, &offset);
        pos.w = light->pos.w;
        PointLight_Add(group, &pos, pos.w, light->unk_18, light->unk_10, light->unk_14,
                light->unk_1C, light->unk_1D, light->unk_1E, light->unk_1F, light->unk_20,
                light->unk_22);
    }
}

void Map_SetupAmbient(void) {
    Light *light = LightGroup_Get(-1);

    sceVu0CopyVector(&map_default_fog.range, &light->range);
    sceVu0ScaleVector(&map_default_fog.color, &light->color, 255.0f);
    map_default_fog.intensity = light->intensity;
}

static void MapObj_Reset(s32 area_id, u32 idx);

MapFog *Map_GetDefaultFog(void) {
    return &map_default_fog;
}

MapFog *Map_FindFog(MapObjArea *area, s32 id) {
    s32 i;
    MapFog *fog;
    u16 count;

    if (area == NULL || id < 0 || id > 127) {
        return NULL;
    }

    count = area->fog_count;
    fog = area->fog;
    for (i = 0; i < count; i++, fog++) {
        if (fog->kind == 1 && fog->id >= 0 && id == fog->id) {
            break;
        }
    }

    if (i == count) {
        return NULL;
    }

    return fog;
}

void Map_SetupLights(MapObjArea *area, s32 group) {
    Vec offset;
    Vec pos;
    s32 i;
    MapFog *fog;

    sceVu0CopyVector(&offset, &area->offset);
    LightGroup_Clear(group);
    for (i = 0; i < area->fog_count; i++) {
        fog = &area->fog[i];
        if (!fog->kind) {
            sceVu0CopyVector(&pos, &fog->pos);
            sceVu0AddVector(&pos, &pos, &offset);
            pos.w = fog->pos.w;
            Light_Add(group, &pos, &fog->color, &fog->range, pos.w, fog->color.w, fog->intensity,
                    fog->exponent);
        }
    }
}

void Map_SetPools(MemPool *pool, struct MdlPool *models) {
    map_area_pool = pool;
    map_mdl_pool = models;
}

static f32 MapObj_GetAnimLength(s32 area_id, s32 idx, u32 anim) {
    MdlInst **handle;
    MdlRes **res_handle;
    u16 anim_idx;
    MapObjState *state;
    MapObjEntry *entry;
    u16 node_idx;
    MapObjArea *area;
    MapObjNode *nodes;
    MapObjNode *node;
    MdlRes *res;
    MapObjAnimationMap *anim_map;
    s32 motion;

    area = MapObj_Find(area_id);
    if (area == NULL) {
        return 0.0f;
    }

    state = &area->states[idx];
    entry = &area->entries[idx];
    node_idx = entry->node_index;
    nodes = area->nodes;
    node = &nodes[node_idx];
    if (state->status && node->flags.f.b3) {
        anim_idx = nodes[node->alternate_node_index].id;
        handle = state->alternate_model;
    } else {
        handle = state->model;
        anim_idx = node_idx;
    }

    if (handle == NULL || *handle == NULL) {
        return 0.0f;
    }

    res_handle = (*handle)->res;
    anim_map = &area->animations[anim_idx];
    if (res_handle == NULL || (res = *res_handle) == NULL) {
        return 0.0f;
    }

    if (res->motion_count <= 0) {
        return 0.0f;
    }

    if (anim >= anim_map->count) {
        return 0.0f;
    }

    motion = anim_map->motion_ids[anim];
    if (motion == 0xFF) {
        return 0.0f;
    }

    if (res_handle && res_handle) {
    } /* empty: keeps the retail instruction order */

    return 30.0f * Mdl_GetMotionLength(res, motion);
}

f32 MapObj_GetAnimLengthById(s32 area_id, s32 id, s32 anim) {
    MapObjEntry *entry;
    MapObjArea *area;
    s32 count;
    s32 i;

    area = MapObj_Find(area_id);
    if (area == NULL) {
        return 0.0f;
    }

    count = area->entry_count;
    i = 0;
    if (i < count) {
        entry = area->entries;
        do {
            if (id == entry->id % 100) {
                return MapObj_GetAnimLength(area_id, i, anim);
            }

            i++;
            entry++;
        } while (i < count);
    }

    return 0.0f;
}

static inline MapObjEntry *MapObj_FindEntryInline(s32 area_id, s32 id) {
    s32 i;
    u16 count;
    MapObjEntry *cur;
    MapObjArea *area;
    MapObjEntry *entries;

    area = MapObj_Find(area_id);
    if (area == NULL) {
        return NULL;
    }

    count = area->entry_count;
    i = 0;
    if (i < count) {
        entries = area->entries;
        cur = entries;
        do {
            if (id == cur->id % 100) {
                return &entries[i];
            }

            i++;
            cur++;
        } while (i < count);
    }

    return NULL;
}

MapObjNode *MapObj_FindNode(s32 area_id, s32 id) {
    MapObjArea *area;
    MapObjEntry *entry;

    area = MapObj_Find(area_id);
    entry = MapObj_FindEntryInline(area_id, id);
    if (area == NULL || entry == NULL) {
        return 0;
    }

    return &area->nodes[entry->node_index];
}

MapObjEntry *MapObj_FindEntry(s32 area_id, s32 id) {
    MapObjArea *area = MapObj_Find(area_id);
    s32 i;

    if (!area) {
        return NULL;
    }

    for (i = 0; i < area->entry_count; i++) {
        if (id == area->entries[i].id % 100) {
            return &area->entries[i];
        }
    }

    return NULL;
}

s32 MapObj_FindEntryIndex(s32 area_id, s32 id) {
    MapObjArea *area = MapObj_Find(area_id);
    s32 i;

    if (!area) {
        return -1;
    }

    for (i = 0; i < area->entry_count; i++) {
        if (id == area->entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

static inline s32 MapObj_FindEntryIndexInline(s32 area_id, s32 id) {
    MapObjArea *area = MapObj_Find(area_id);
    s32 i;

    if (area == NULL) {
        return -1;
    }

    for (i = 0; i < area->entry_count; i++) {
        if (id == area->entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapObj_GetBoneMatrix(s32 area_id, s32 id, u32 mesh, Mtx *out) {
    MapObjArea *area = MapObj_Find(area_id);
    u32 i = MapObj_FindEntryIndexInline(area_id, id);
    MdlInst **handle;
    MdlRes *res;
    MdlFrame *frame;
    MapObjState *state;

    if (area != NULL && i < area->entry_count) {
        state = &area->states[i];
        handle = state->model;
        if (handle == NULL || *handle == NULL) {
            return;
        }

        if ((*handle)->res == NULL || (res = *(*handle)->res) == NULL) {
            return;
        }

        frame = Mdl_GetFrameData(handle);
        if (mesh < res->mesh_count) {
            sceVu0CopyMatrix(out, &frame->bones[mesh + 1].m);
        }
    }
}

void MapObj_SetTransform(s32 area_id, s32 id, Mtx *mtx) {
    MapObjArea *area = MapObj_Find(area_id);
    u32 i = MapObj_FindEntryIndexInline(area_id, id);
    MapObjState *state;

    if (area != NULL && i < area->entry_count) {
        state = &area->states[i];
        sceVu0CopyMatrix(&state->transform, mtx);
        state->refresh_frames = 2;
    }
}

static inline s32 MapObj_AreaEntryIndexInline(MapObjArea *area, s32 id) {
    s32 i;

    if (area == 0) {
        return -1;
    }

    for (i = 0; i < area->entry_count; i++) {
        if (id == area->entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapObj_GetTransform(s32 area_id, s32 id, Mtx *out) {
    MapObjArea *area = MapObj_Find(area_id);
    u32 idx = MapObj_AreaEntryIndexInline(MapObj_Find(area_id), id);

    if (area != 0 && idx < area->entry_count) {
        sceVu0CopyMatrix(out, &area->states[idx].transform);
    }
}

static inline s32 MapObj_FindEntryIndexInlineB(s32 area_id, s32 id) {
    MapObjArea *area = MapObj_Find(area_id);
    s32 i;

    if (area == 0) {
        return -1;
    }

    for (i = 0; i < area->entry_count; i++) {
        if (id == area->entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapObj_ResetById(s32 area_id, s32 id) {
    MapObj_Reset(area_id, MapObj_FindEntryIndexInlineB(area_id, id));
}

void MapObj_Trigger(s32 area_id, s32 idx) {
    MapObj_TriggerEx(area_id, idx, 0);
}

static inline s32 MapObj_FindEntryIndexInlineC(s32 area_id, s32 id) {
    MapObjArea *area;
    MapObjEntry *entry;
    s32 count;
    s32 i;

    area = MapObj_Find(area_id);
    if (area == NULL) {
        return -1;
    }

    count = area->entry_count;
    i = 0;
    if (i < count) {
        entry = area->entries;
        do {
            if (id == entry->id % 100) {
                return i;
            }

            i++;
            entry++;
        } while (i < count);
    }

    return -1;
}

void MapObj_TriggerById(s32 area_id, s32 id) {
    MapObj_TriggerEx(area_id, MapObj_FindEntryIndexInlineC(area_id, id), 0);
}

u16 MapObj_GetLight(s32 area_id, s32 id) {
    MapObjArea *area = MapObj_Find(area_id);
    s32 i = MapObj_FindEntryIndexInline(area_id, id);

    if (area == NULL) {
        return 0;
    }

    if (i < 0 || i >= area->entry_count) {
        return 0;
    }

    return area->states[i].light_index;
}

void MapObj_SetLight(s32 area_id, s32 id, s32 light) {
    MapObjArea *area = MapObj_Find(area_id);
    s32 i = MapObj_FindEntryIndexInline(area_id, id);

    if (area != NULL) {
        if (i < 0 || i >= area->entry_count) {
            return;
        }

        area->states[i].light_index = light;
    }
}

void MapObj_CheckProximity(MapObjEntry *entry, MapObjState *state, s32 area_id, s32 idx) {
    MapObjArea *area;
    MapObjNode *node;
    MdlFrame *frame;
    MapObjMsg msg;
    Vec delta;

    area = MapObj_Find(area_id);
    if (area == NULL) {
        return;
    }

    if (entry->id % 100 == 0) {
        return;
    }

    node = &area->nodes[entry->node_index];
    frame = Mdl_GetFrameData(state->model);
    Player_GetFootPos(&delta);
    sceVu0SubVector(&delta, &delta, &frame->bones[1].m.m[3]);
    if (!node->unk_13.f.b3) {
        delta.y = 0.0f;
    }

    memset(&msg, 0, sizeof(MapObjMsg));
    msg.type = TRIGGER_NEAR;
    msg.a = entry->id % 100;
    msg.b = area_id;
    msg.c = idx;
    msg.w = sqrtf(sceVu0InnerProduct(&delta, &delta));
    Event_CheckTrigger(&msg);
}

static void MapObj_Reset(s32 area_id, u32 idx) {
    MapObjArea *area;
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlRes **res;
    MdlInst **handle;
    MdlFrame *frame;
    s32 mode;

    area = MapObj_Find(area_id);
    if (area != NULL) {
        entry = &area->entries[idx];
        state = &area->states[idx];
        node = &area->nodes[entry->node_index];
        if (node->type == 2 && state->status) {
            MapState_SetField(area->id, idx, MapState_GetField(area->id, idx) & ~1);
            state->status = 0;
            state->visible = 1;
            state->finished = 0;
            state->alpha = 1.0f;
            handle = state->model;
            if (handle == NULL || *handle == NULL) {
                return;
            }

            res = (*handle)->res;
            if (res == NULL || *res == NULL) {
                return;
            }

            if (node->flags.f.b0 && (*res)->motion_count != 0) {
                mode = entry->flags.mode;
                if (mode == 1) {
                    MapObj_SetAnimFrame(area, idx, 0, 0x80, 0.0f, 1.0f);
                } else if (mode == 2) {
                    MapObj_SetAnimFrame(area, idx, 0, 0, 0.0f, 1.0f);
                    state->idle_anim = 1;
                }

                Mdl_AnimateAll(*handle, (*handle)->motion, (*handle)->frame);
            }

            sceVu0CopyVector(&(*handle)->root_offset, &area->offset);
            Mdl_UpdateBoneMatricesCur(*handle, (Mtx *)state);
            state->refresh_frames = 2;
            if (state->sfx != NULL) {
                frame = Mdl_GetFrameData(handle);
                if (node->sfx_mesh < (*res)->mesh_count) {
                    Sfx_SetTransform(state->sfx, &frame->bones[node->sfx_mesh + 1].m);

                    return;
                }

                Sfx_SetTransform(state->sfx, &frame->bones[1].m);
            }
        }
    }
}
