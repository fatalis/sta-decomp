#include "game/map_object.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/save.h"
#include "game/sound.h"
#include "sdk/libvu0.h"
#include "game/model.h"
#include "game/math.h"
#include "game/texture.h"
#include "game/enemy.h"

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
        ItemObj_FreeOwned(handle);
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
    Mtx_Compose(m, pos, rot, scl);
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
            Mtx_Compose(mat, pos, rot, scl);
            sceVu0AddVector(mat[3], mat[3], offset);
            Sfx_SetMatrixOrAim(slot->effect, mat);
        }
    }
}

void Map_SpawnItems(MapObjArea *area, MapObjArea **handle) {
    f32 offset[4];
    f32 pos[4];
    f32 rot[4];
    u32 i;
    MapItemState *state;
    MapItem *item;
    s32 item_id;
    s16 thrown_id;

    sceVu0CopyVector(offset, &area->offset);
    for (i = 0; i < area->ite_count; i++) {
        item = &area->items[i];
        state = &area->item_states[i];
        item_id = (s16)item->item_id;
        if ((!item->b0 || Save_GetNewGamePlus() != 0) && MapState_TestBit(area->id, i) == 0 &&
                Inventory_CountItem((s16)item_id, 0) != 0) {
            state->frame = Frame_IncCounter();
            state->object = ItemObj_SpawnFromSource(handle, item, i, (Vec *)offset);
        }
    }
    for (i = 0; i < 0x10; i++) {
        thrown_id = MapState_GetObjectPos(area->id, i, pos, rot);
        if (thrown_id > 0 && Inventory_CountItem((s16)thrown_id, 0) != 0) {
            ItemObj_SpawnThrown(handle, thrown_id, (Vec *)pos, (Vec *)rot, (Vec *)offset);
        }
    }
}

void Map_InitObjects(MapObjArea *area_in) {
    MapObjArea *area = (MapObjArea *)area_in;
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
