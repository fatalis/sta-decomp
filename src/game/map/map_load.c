#include "game/map_object.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/enemy.h"

/* Kept for the match: the declaration order, and the re-reads of the loaded area
 * through map_areas[other] instead of reusing loaded. */
void Map_LoadArea(MapObjArea *area, MapAreaLink *link, s32 install) {
    MapStreamResult info;
    Vec pos;
    Vec offset;
    Vec light_pos;
    Vec offset_b;
    Vec plight_pos;
    s16 side;
    MapObjArea *area_b;
    s32 j;
    MapPointLight *plight;
    MapObjArea *loaded;
    s32 i;
    MapFog *fog;
    s32 state;
    s16 other;
    Flags8 *flags;
    s32 group;

    side = -1;
    if (area->id == link->id) {
        return;
    }

    if ((map_areas[0]) && *(map_areas[0]) == area) {
        side = 0;
    }

    if ((map_areas[1]) && *(map_areas[1]) == area) {
        side = 1;
    }

    other = !side;
    if (map_slot != other && map_areas[side]) {
        sceVu0CopyVector(&pos, &(*map_areas[side])->offset);
        if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
            recenter_state = 1;
            pos.w = 0.0f;
            sceVu0CopyVector(&recenter_offset, &pos);
        }
    }

    if (map_areas[0]) {
        sceVu0CopyVector(&pos, &(*map_areas[0])->offset);
    }

    if (map_areas[1]) {
        sceVu0CopyVector(&pos, &(*map_areas[1])->offset);
    }

    group = other;
    map_slot = group;
    pos.x = -1.0f * link->x;
    pos.y = -1.0f * link->y;
    pos.z = -1.0f * link->z;
    pos.w = 0.0f;
    if (map_areas[other]) {
        if (link->id == (*map_areas[other])->id) {
            return;
        }

        flags = &(*map_areas[other])->flags;
        if (!flags->f.b3) {
            flags->f.b3 = 1;

            return;
        }

        LightGroup_Clear(group);
        PointLightGroup_Clear(group);
        Map_FreeArea(map_areas[other]);
        map_areas[other] = 0;

        return;
    }

    state = Map_StreamGetResult(&info);
    if (info.area_id != -1) {
        if (info.area_id == link->id) {
            if (install != 0 && (u8)state != 0 && (u8)state != 2) {
                Map_StreamStart();
                map_areas[other] = info.area;
                loaded = *map_areas[other];
                sceVu0CopyVector(&offset, &loaded->offset);
                LightGroup_Clear(group);
                for (i = 0; i < loaded->fog_count; i++) {
                    fog = &loaded->fog[i];
                    if (fog->kind == 0) {
                        sceVu0CopyVector(&light_pos, &fog->pos);
                        sceVu0AddVector(&light_pos, &light_pos, &offset);
                        light_pos.w = fog->pos.w;
                        Light_Add(group, &light_pos, &fog->color, &fog->range, light_pos.w,
                                fog->color.w, fog->intensity, fog->exponent);
                    }
                }

                area_b = *map_areas[other];
                sceVu0CopyVector(&offset_b, &area_b->offset);
                PointLightGroup_Clear(group);
                for (j = 0; j < area_b->eff_count; j++) {
                    plight = &area_b->eff[j];
                    sceVu0CopyVector(&plight_pos, &plight->pos);
                    sceVu0AddVector(&plight_pos, &plight_pos, &offset_b);
                    plight_pos.w = plight->pos.w;
                    PointLight_Add(group, &plight_pos, plight_pos.w, plight->unk_18, plight->unk_10,
                            plight->unk_14, plight->unk_1C, plight->unk_1D, plight->unk_1E,
                            plight->unk_1F, plight->unk_20, plight->unk_22);
                }
            }
        } else {
            Map_FreeArea(info.area);
            info.area = 0;
            Map_StreamFlush();
        }
    } else {
        Map_RequestArea(link->id, &pos, 0);
    }
}

MapObjArea **player_map_area;
u32 player_area_id;
s32 map_alloc_area_id;

void Map_FreeArea(MapObjArea **handle) {
    MapObjArea *area;
    MdlRes **res;
    s32 i;
    MapObjState *state;

    if (handle == NULL || (area = *handle) == NULL) {
        return;
    }

    res = area->res;
    if (player_map_area == handle) {
        player_map_area = NULL;
    }

    if (area->flags.b & 1) {
        Map_ResetArea(*handle);
        for (i = 0; i < area->entry_count; i++) {
            state = &area->states[i];
            if (state->sfx) {
                Sfx_Release(state->sfx);
            }

            Mdl_DestroyInstance(map_mdl_pool, state->model);
            if (state->alternate_model) {
                Mdl_DestroyInstance(map_mdl_pool, state->alternate_model);
            }
        }

        for (i = 0; i < area->enemy_count; i++) {
            Enemy_Destroy(area->enemies[i]);
        }

        for (i = 0; i < area->spawn_count; i++) {
            if (area->spawn_states[i].enemy) {
                Enemy_Destroy(area->spawn_states[i].enemy);
            }
        }

        ItemObj_FreeOwned((s32 *)handle);
        for (i = 0; i < area->sfx_count; i++) {
            if (area->sfx_slots[i].effect) {
                Sfx_Release(area->sfx_slots[i].effect);
            }
        }

        Sfx_FreeStam(area->sfx_list, 0x20);
        for (i = 0; i < area->ltp_count; i++) {
            Glow_Release(area->glows[i]);
        }

        Mdl_ReleaseTexAnims(res);
        if ((*res)->has_tex_dict) {
            Tex_ReleaseList((*res)->file);
        }

        Mdl_DestroyInstance(map_mdl_pool, area->part_states->model);
        if (area->script) {
            Pool_Free(map_area_pool, area->script);
        }

        Pool_Free(map_area_pool, area->work);
    } else if (res) {
        Mdl_ReleaseTexAnims(res);
        if ((*res)->has_tex_dict) {
            Tex_ReleaseList((*res)->file);
        }

        Mdl_Free(map_mdl_pool, res);
    } else if (area->file) {
        Pool_Free(map_area_pool, area->file);
    }

    Pool_Free(map_area_pool, handle);
}

void Map_FreeAll(void) {
    MapStreamResult stream;

    Map_StreamGetResult(&stream);
    if (stream.area) {
        Map_FreeArea(stream.area);
    }

    Map_StreamFlush();
    if (map_areas[0]) {
        PointLightGroup_Clear(0);
        LightGroup_Clear(0);
        Map_FreeArea(map_areas[0]);
        map_areas[0] = 0;
    }

    if (map_areas[1]) {
        PointLightGroup_Clear(1);
        LightGroup_Clear(1);
        Map_FreeArea(map_areas[1]);
        map_areas[1] = 0;
    }

    SndEmit_KillAll();
    player_area_id = 0;
    MapSe_Flush();
}

void Map_DecodeTransform(MapTransform *t, Vec *pos, Vec *rot, Vec *scale) {
    pos->x = t->pos[0];
    rot->x = 0.00024414062f * t->rot[0];
    scale->x = 0.00024414062f * (u32)t->scale[0];
    pos->y = t->pos[1];
    rot->y = 0.00024414062f * t->rot[1];
    scale->y = 0.00024414062f * (u32)t->scale[1];
    pos->z = t->pos[2];
    rot->z = 0.00024414062f * t->rot[2];
    scale->z = 0.00024414062f * (u32)t->scale[2];
    pos->w = 1.0f;
    rot->w = 0.0f;
    scale->w = 1.0f;
}

void Map_BuildNodeMatrix(Mtx *m, MapTransform *t) {
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    s32 k;

    for (k = 0; k < 3; k++) {
        pos[k] = t->pos[k];
        rot[k] = 0.00024414062f * t->rot[k];
        scl[k] = 0.00024414062f * u2f(t->scale[k]);
    }

    pos[3] = 1.0f;
    rot[3] = 0.0f;
    scl[3] = 1.0f;
    Mtx_Compose(m, (Vec *)pos, (Vec *)rot, (Vec *)scl);
}

void Map_SpawnSfx(MapObjArea *area) {
    f32 offset[4];
    f32 mat[4][4];
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    u32 i;
    s32 k;
    MapSfxEntry *entry;
    MapSfxSlot *slot;

    sceVu0CopyVector(offset, &area->offset);
    for (i = 0; i < area->sfx_count; i++) {
        entry = &area->sfx_entries[i];
        slot = &area->sfx_slots[i];
        if (Sfx_IsLoaded(entry->effect_id)) {
            slot->effect = Sfx_Spawn(entry->effect_id, entry->b0, entry->b1, entry->b2);
            slot->loaded = 1;
        } else {
            slot->effect = Sfx_SpawnFromStam(entry->effect_id, (*area->res)->file, area->sfx_list,
                    entry->b0, entry->b1, entry->b2);
            slot->loaded = 0;
        }

        if (entry->b0) {
            slot->manual_visibility = 1;
        }

        if (slot->effect) {
            for (k = 0; k < 3; k++) {
                pos[k] = (&entry->pos[0])[k];
                rot[k] = 0.00024414062f * (&entry->rot[0])[k];
                scl[k] = 0.00024414062f * u2f((&entry->scale[0])[k]);
            }

            pos[3] = 1.0f;
            rot[3] = 0.0f;
            scl[3] = 1.0f;
            Mtx_Compose((Mtx *)mat, (Vec *)pos, (Vec *)rot, (Vec *)scl);
            sceVu0AddVector(mat[3], mat[3], offset);
            Sfx_SetMatrixOrAim(slot->effect, mat);
        }
    }
}

void Map_SpawnItems(MapObjArea *area, MapObjArea **handle) {
    Vec offset;
    Vec pos;
    Vec rot;
    u32 i;
    MapItemState *state;
    MapItem *item;
    s32 item_id;
    s16 thrown_id;

    sceVu0CopyVector(&offset, &area->offset);
    for (i = 0; i < area->ite_count; i++) {
        item = &area->items[i];
        state = &area->item_states[i];
        item_id = (s16)item->item_id;
        if ((!item->b0 || Save_GetNewGamePlus() != 0) && MapState_TestBit(area->id, i) == 0 &&
                Inventory_CanObtain((s16)item_id, 0) != 0) {
            state->frame = Frame_IncCounter();
            state->object = ItemObj_SpawnFromSource(handle, item, i, &offset);
        }
    }

    for (i = 0; i < 0x10; i++) {
        thrown_id = MapState_GetObjectPos(area->id, i, &pos, &rot);
        if (thrown_id > 0 && Inventory_CanObtain((s16)thrown_id, 0) != 0) {
            ItemObj_SpawnThrown(handle, thrown_id, &pos, &rot, &offset);
        }
    }
}

void Map_InitObjects(MapObjArea *area) {
    u32 i;

    area->spawned[0] = 0;
    area->spawned[1] = 0;
    area->respawn_held[0] = 0;
    area->respawn_held[1] = 0;
    area->respawn_enabled[0] = 0;
    area->respawn_enabled[1] = 0;
    area->enemies_active = 0;
    for (i = 0; i < area->spawn_count; i++) {
        area->spawn_states[i].enemy = 0;
    }
}

#define CHUNK_ID(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define CHUNK_TAG(s) CHUNK_ID((s)[0], (s)[1], (s)[2], (s)[3])

static inline s32 Map_ChunkOffset(StamBlock *data, s32 base) {
    return (s32)Stam_GetData(data) - base;
}

StamChunk *Map_FindChunk(MapObjArea *area, s32 root_in, s32 base) {
    StamChunk *root = (StamChunk *)root_in;
    u32 i;
    u32 j;
    StamChunk *section;
    StamChunk *objects = NULL;

    if (root->tag != CHUNK_ID('S', 'T', 'A', 'M')) {
        return NULL;
    }

    section = (StamChunk *)((u8 *)root + root->child_offset);
    for (i = 0; i < root->child_count;
            section = (StamChunk *)((u8 *)section + section->size), i++) {
        if (section->tag == CHUNK_TAG("STMI")) {
            StamChunk *chunk;

            j = 0;
            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (; j < section->child_count;
                    j++, chunk = (StamChunk *)((u8 *)chunk + chunk->size)) {
                StamBlock *data = &chunk->block;

                switch (chunk->tag) {
                case CHUNK_ID('P', 'A', 'R', 'a'):
                    area->par_offset = Map_ChunkOffset(data, base);
                    area->part_count = data->count;
                    break;
                case CHUNK_ID('O', 'B', 'J', 'a'):
                    area->obj_offset = Map_ChunkOffset(data, base);
                    area->entry_count = data->count;
                    break;
                case CHUNK_ID('C', 'H', 'R', 'a'):
                    area->chr_offset = Map_ChunkOffset(data, base);
                    area->spawn_count = data->count;
                    break;
                case CHUNK_ID('I', 'T', 'E', 'a'):
                    area->ite_offset = Map_ChunkOffset(data, base);
                    area->ite_count = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'D', 'a'):
                    area->ltd_offset = Map_ChunkOffset(data, base);
                    area->ltd_count = data->count;
                    break;
                case CHUNK_ID('F', 'O', 'G', 'a'):
                    area->fog_offset = Map_ChunkOffset(data, base);
                    area->fog_count = data->count;
                    break;
                case CHUNK_ID('E', 'F', 'F', 'a'):
                    area->eff_offset = Map_ChunkOffset(data, base);
                    area->eff_count = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'P', 'a'):
                    area->ltp_offset = Map_ChunkOffset(data, base);
                    area->ltp_count = data->count;
                    break;
                case CHUNK_ID('S', 'E', '_', 'a'):
                    area->se_offset = Map_ChunkOffset(data, base);
                    area->se_count = data->count;
                    break;
                case CHUNK_ID('S', 'F', 'X', 'b'):
                    area->sfx_offset = Map_ChunkOffset(data, base);
                    area->sfx_count = data->count;
                    break;
                case CHUNK_ID('G', 'R', 'P', 'a'):
                    area->grp_offset = Map_ChunkOffset(data, base);
                    break;
                case CHUNK_ID('S', 'C', 'R', 'a'):
                    area->scr_offset = Map_ChunkOffset(data, base);
                    if (data->size == 0) {
                        area->scr_offset = 0;
                    }

                    break;
                case CHUNK_ID('S', 'Y', 'S', 'a'): {
                    MapSys *sys;

                    area->sys_offset = Map_ChunkOffset(data, base);
                    sys = (MapSys *)(base + area->sys_offset);
                    if (sys->cull_far == 0) {
                        sys->cull_far = 3000;
                    }

                    break;
                }
                case CHUNK_ID('R', 'O', 'U', 'T'):
                    area->rout_offset = Map_ChunkOffset(data, base);
                    if (data->size == 0) {
                        area->rout_offset = 0;
                    }

                    break;
                }
            }
        }

        if (section->tag == CHUNK_TAG("STEM")) {
            StamChunk *chunk;

            j = 0;
            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (; j < section->child_count;
                    j++, chunk = (StamChunk *)((u8 *)chunk + chunk->size)) {
                StamBlock *data = &chunk->block;

                switch (chunk->tag) {
                case CHUNK_ID('M', 'S', 'G', 'a'):
                    area->msg_offset = Map_ChunkOffset(data, base);
                    break;
                }
            }
        }

        if (section->tag == CHUNK_TAG("STOI")) {
            StamChunk *chunk;

            objects = section;
            j = 0;
            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (; j < section->child_count;
                    j++, chunk = (StamChunk *)((u8 *)chunk + chunk->size)) {
                StamBlock *data = &chunk->block;

                switch (chunk->tag) {
                case CHUNK_ID('O', 'M', 'D', 'a'):
                    area->node_offset = Map_ChunkOffset(data, base);
                    area->animation_count = data->count;
                    break;
                case CHUNK_ID('S', 'T', 'A', 'M'):
                    break;
                }
            }
        }
    }

    return objects;
}
