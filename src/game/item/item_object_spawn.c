#include "game/item.h"
#include "game/save.h"
#include "sdk/string.h"
#include "game/map.h"
#include "game/effect.h"
#include "game/file_hash.h"

/* The item overlay file Item_LoadTables reads: a header, then count ItemOverlay records. */
typedef struct {
    s32 unk_00;
    u32 count;
    s32 unk_08;
    s32 unk_0C;
} ItemOverlayFile;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
ItemDefinition *item_defs;
s32 item_object_sbss_002022AC;
s32 item_object_sbss_002022A8;
struct Obj3D *item_event_obj;
struct MdlPool *item_mdl_pool;
s32 item_object_sbss_0020229C;
s32 item_object_sbss_00202298;
s32 item_object_sbss_00202294;
MemPool *item_mem_pool;
s32 item_mdl_cancel;
Obj3D *item_mdl_pending;
Vec item_spawn_from_map_ones = { 1.0f, 1.0f, 1.0f, 1.0f };
Float4 item_object_spawn_data_001F3820 = { { 1.0f, 1.0f, 1.0f, 1.0f } };
Float4 item_object_spawn_data_001F3830 = { { 1.0f, 1.0f, 1.0f, 1.0f } };

static void ItemObj_ClearTables(void);

Obj3D *ItemObj_SpawnAt(s16 id, Vec *pos, Vec *rot) {
    Obj3D *o = 0;
    ItemDefinition *defs = item_defs;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (item_object_spawn_bss_004AC630[i].item_id == -1) {
            o = &item_object_spawn_bss_004AC630[i];
            break;
        }
    }

    if (o == 0) {
        return 0;
    }

    o->item_id = id;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A8.f.b2 = 1;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    o->scale.w = 0.0f;
    Mtx_Compose(o, pos, rot, &defs[id].model_scale);
    if (item_mdl_pending == 0) {
        item_mdl_pending = o;
    }

    return o;
}

Obj3D *ItemObj_Spawn(s16 id) {
    Obj3D *o = 0;
    ItemDefinition *defs = item_defs;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (item_object_spawn_bss_004AC630[i].item_id == -1) {
            o = &item_object_spawn_bss_004AC630[i];
            break;
        }
    }

    if (o == 0) {
        return 0;
    }

    o->item_id = id;
    o->visibility_bit = -1;
    o->light_index = -1;
    o->fog_id = -1;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A8.f.b2 = 1;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->alpha = 1.0f;
    sceVu0CopyMatrix(o, &mtx_identity);
    if (item_mdl_pending == 0) {
        item_mdl_pending = o;
    }

    return o;
}

static inline void ItemObj_UpdateMatrixB(Obj3D *o) {
    ItemDefinition *defs = item_defs;

    if (o != NULL && o->item_id != -1) {
        if (((u64)((s64)o->unk_A9.b << 0x3E) >> 0x3F) != 0) {
            Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
        } else {
            Mtx local;
            ItemDefinition *def = &defs[o->item_id];

            Mtx_Compose(&local, &def->model_pos, &def->model_rot, &def->model_scale);
            Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
            sceVu0MulMatrix(o, o, &local);
        }

        sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
    }
}

Obj3D *ItemObj_Drop(MapObjArea **owner, s16 id, Vec *pos, Vec *rot, s32 ground, s32 rel) {
    Float4 scale;
    ItemDefinition *defs;
    Obj3D *o;
    s32 side;

    defs = item_defs;
    scale = item_object_spawn_data_001F3830;
    side = -1;
    if (map_areas[0] == owner) {
        side = 0;
    }

    if (map_areas[1] == owner) {
        side = 1;
    }

    o = ItemObj_AllocSlot(id, side);
    if (o == 0) {
        return 0;
    }

    o->item_id = id;
    o->map_item_id = 0;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = 0;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A8.f.b6 = ground;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->area = owner;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    o->rot.z = 0.0f;
    o->rot.x = 0.0f;
    sceVu0CopyVector(&o->scale, &scale);
    if (owner != 0) {
        Map_CopyOrigin(*owner, &o->offset);
        if (rel != 0) {
            sceVu0SubVector(&o->pos, &o->pos, &o->offset);
        }
    }

    ItemObj_UpdateMatrixB(o);
    if (ground != 0) {
        if (ItemObj_FindGround(owner, &o->m.m[3], &o->ground_y) == 0) {
            o->item_id = -1;
            *(s16 *)&o->unk_A8 = 0;
            o->draw_mode.w = 0;
            o->area = 0;

            return 0;
        }

        o->ground_y -= o->offset.y;
    }

    item_spawn_lists.list[side][item_spawn_lists.count[side]++] = o;
    ItemObj_SaveState();
    if (item_mdl_pending == 0) {
        item_mdl_pending = o;
    }

    return o;
}

static inline void ItemObj_UpdateMatrix(Obj3D *o) {
    Mtx local;
    ItemDefinition *def;
    ItemDefinition *defs = item_defs;

    if (o == NULL) {
        return;
    }

    if (o->item_id == -1) {
        return;
    }

    if (o->unk_A9.f.b1) {
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
    } else {
        def = &defs[o->item_id];
        Mtx_Compose(&local, &def->model_pos, &def->model_rot, &def->model_scale);
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
        sceVu0MulMatrix(o, o, &local);
    }

    sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
}

Obj3D *ItemObj_SpawnThrown(MapObjArea **area, s16 id, Vec *pos, Vec *rot, Vec *offset) {
    ItemDefinition *defs;
    s32 side;
    Obj3D *o;
    s32 bank;
    Float4 scale;

    defs = item_defs;
    scale = item_object_spawn_data_001F3820;
    side = -1;
    if (map_areas[0] == player_map_area) {
        side = 0;
    }

    if (map_areas[1] == player_map_area) {
        side = 1;
    }

    bank = !side;
    o = ItemObj_AllocSlot(id, bank);
    if (o == NULL) {
        return NULL;
    }

    o->item_id = id;
    o->map_item_id = 0;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = 0;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A8.f.b6 = 0;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->area = area;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    sceVu0CopyVector(&o->scale, &scale);
    sceVu0CopyVector(&o->offset, offset);
    ItemObj_UpdateMatrix(o);
    item_spawn_lists.list[bank][item_spawn_lists.count[bank]++] = o;
    if (item_mdl_pending == NULL) {
        item_mdl_pending = o;
    }

    return o;
}

Obj3D *ItemObj_SpawnFromMap(MapObjArea **area, s16 id, Vec *pos, Vec *rot, s16 slot) {
    ItemDefinition *defs;
    s32 side;
    Obj3D *o;
    /* volatile: retail reloads every member read through this pointer. */
    volatile s16 *used;
    Vec scale;

    defs = item_defs;
    scale = item_spawn_from_map_ones;
    side = -1;
    if (map_areas[0] == area) {
        side = 0;
    }

    if (map_areas[1] == area) {
        side = 1;
    }

    used = &item_spawn_lists.pool_used[side];
    if (!(*used < 0x40)) {
        return NULL;
    }

    o = &item_objs_map[side][*used];
    if (o->item_id != -1) {
        ItemObj_Free(o);
    }

    o->item_id = id;
    o->map_item_id = 0;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = slot;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A9.f.b2 = 1;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->area = area;
    o->alpha = 1.0f;
    o->pick_delay = 0x2D;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    o->rot.z = 0.0f;
    o->rot.x = 0.0f;
    sceVu0CopyVector(&o->scale, &scale);
    if (area != NULL) {
        Map_CopyOrigin(*area, &o->offset);
    }

    ItemObj_UpdateMatrix(o);
    (*used)++;
    if (item_mdl_pending == NULL) {
        item_mdl_pending = o;
    }

    return o;
}

Obj3D *ItemObj_SpawnFromSource(MapObjArea **area, MapItem *item, u16 slot, Vec *offset) {
    ItemDefinition *defs;
    s32 side;
    s32 bank;
    Obj3D *o;

    defs = item_defs;
    side = -1;
    if (map_areas[0] == player_map_area) {
        side = 0;
    }

    if (map_areas[1] == player_map_area) {
        side = 1;
    }

    bank = !side;
    if (slot >= 0x40) {
        return NULL;
    }

    if (slot >= item_spawn_lists.pool_used[bank]) {
        item_spawn_lists.pool_used[bank] = slot + 1;
    }

    o = &item_objs_map[bank][slot];
    if (o->item_id != -1) {
        ItemObj_Free(o);
    }

    o->item_id = item->item_id;
    o->map_item_id = item->id;
    o->visibility_bit = item->visibility_bit;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = slot;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A9.f.b1 = item->b1;
    o->draw_mode.w = defs[item->item_id].draw_mode.w;
    o->area = area;
    o->alpha = 1.0f;
    Map_DecodeTransform((MapTransform *)item, &o->pos, &o->rot, &o->scale);
    sceVu0CopyVector(&o->offset, offset);
    ItemObj_UpdateMatrix(o);
    if (item_mdl_pending == NULL) {
        item_mdl_pending = o;
    }

    return o;
}

void ItemObj_PickUp(Obj3D *o) {
    if (o->pool == 0) {
        s32 *area = *o->area;

        if (o->unk_A9.f.b2) {
            MapState_SetField(*area, o->slot, MapState_GetField(*area, o->slot) | 2);
        } else {
            MapState_SetBit(*area, o->slot);
        }
    }

    ItemObj_Free(o);
    if (o->pool == 1) {
        ItemObj_SaveState();
    }
}

void ItemObj_Free(Obj3D *o) {
    s32 bank;
    s32 k;

    if (o == 0) {
        return;
    }

    if (o->item_id == -1) {
        return;
    }

    if (o == item_mdl_pending) {
        item_mdl_cancel = 1;
    }

    if (o->unk_A8.b & 1) {
        if (o->sfx != 0) {
            Sfx_Release(o->sfx);
        }

        if (o->sfx_weapon != 0) {
            Sfx_Release(o->sfx_weapon);
        }

        for (k = 0; k < 4; k++) {
            if (o->sfx_armour[k / 2][k % 2] != 0) {
                Sfx_Release(o->sfx_armour[k / 2][k % 2]);
            }
        }

        Mdl_DestroyInstance(item_mdl_pool, o->mdl);
        o->mdl = 0;
    }

    o->item_id = -1;
    o->flags = 0;
    switch (o->pool) {
    case 0:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = 0;
        break;
    case 1:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = 1;
        for (bank = 0; bank < 2; bank++) {
            for (k = 0; k < item_spawn_lists.count[bank]; k++) {
                if (item_spawn_lists.list[bank][k] == o) {
                    break;
                }
            }

            if (k >= item_spawn_lists.count[bank]) {
                continue;
            }

            goto cond;
body:
            item_spawn_lists.list[bank][k] = item_spawn_lists.list[bank][k + 1];
            k++;
cond:
            if (k < item_spawn_lists.count[bank] - 1) {
                goto body;
            }

            item_spawn_lists.count[bank]--;
            break;
        }

        break;
    case 2:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = 2;
        break;
    }

    o->alpha = 1.0f;
    o->visibility_bit = -1;
    o->fog_id = -1;
}

void ItemObj_FreeOwned(s32 *area) {
    s32 bank;
    s32 i;
    Obj3D *o;

    bank = -1;
    if (map_areas[0] == area) {
        bank = 0;
    }

    if (map_areas[1] == area) {
        bank = 1;
    }

    for (i = 0, o = item_objs_map[bank]; i < 64; i++, o++) {
        ItemObj_Free(o);
    }

    for (i = 0, o = item_objs_dropped[bank]; i < 16; i++, o++) {
        ItemObj_Free(o);
    }

    item_spawn_lists.pool_used[bank] = 0;
    item_spawn_lists.count[bank] = 0;
}

void ItemObj_FreeAll(void) {
    s32 i;

    if (item_mdl_load.buf != 0) {
        Pool_Free(item_mem_pool, item_mdl_load.buf);
    }

    if (item_mdl_load.task != 0) {
        Res_Free(item_mdl_load.task);
        item_mdl_load.task = 0;
    }

    item_mdl_load.buf = 0;
    item_mdl_load.task = 0;
    item_mdl_pending = 0;
    item_mdl_load.loaded = 0;
    item_mdl_cancel = 0;
    item_mdl_load.lz_started = 0;
    for (i = 0; i < 64; i++) {
        ItemObj_Free(&item_objs_map[0][i]);
        ItemObj_Free(&item_objs_map[1][i]);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_Free(&item_objs_dropped[0][i]);
        ItemObj_Free(&item_objs_dropped[1][i]);
    }

    for (i = 0; i < 4; i++) {
        ItemObj_Free(&item_object_spawn_bss_004AC630[i]);
    }

    item_spawn_lists.pool_used[0] = 0;
    item_spawn_lists.pool_used[1] = 0;
    item_spawn_lists.count[0] = 0;
    item_spawn_lists.count[1] = 0;
}

void ItemObj_SetPools(MemPool *pool, struct MdlPool *models) {
    item_mem_pool = pool;
    item_mdl_pool = models;
    ItemObj_ClearTables();
}

void ItemObj_Init(void) {
    ItemObj_ClearTables();
    memset(&item_mdl_load, 0, 0x1C);
    Res_RegisterPoller(ItemMdl_Update);
    if (item_mdl_load.buf != 0) {
        Pool_Free(item_mem_pool, item_mdl_load.buf);
    }

    if (item_mdl_load.task != 0) {
        Res_Free(item_mdl_load.task);
        item_mdl_load.task = 0;
    }

    item_mdl_load.buf = 0;
    item_mdl_pending = 0;
    item_mdl_load.task = 0;
    item_mdl_cancel = 0;
    item_mdl_load.loaded = 0;
    item_mdl_load.lz_started = 0;
}

static inline void ItemObj_InitSlot(Obj3D *o, s16 pool) {
    o->item_id = -1;
    o->pool = pool;
    o->alpha = 1.0f;
    o->visibility_bit = -1;
    o->fog_id = -1;
}

static void ItemObj_ClearTables(void) {
    u32 i;

    memset((void *)&item_spawn_lists, 0, sizeof(ItemSpawnLists));
    memset(item_objs_map, 0, sizeof(item_objs_map));
    memset(item_objs_dropped, 0, sizeof(item_objs_dropped));
    memset(item_object_spawn_bss_004AC630, 0, sizeof(item_object_spawn_bss_004AC630));
    for (i = 0; i < 64; i++) {
        ItemObj_InitSlot(&item_objs_map[0][i], 0);
        ItemObj_InitSlot(&item_objs_map[1][i], 0);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_InitSlot(&item_objs_dropped[0][i], 1);
        ItemObj_InitSlot(&item_objs_dropped[1][i], 1);
    }

    ItemObj_InitSlot(&item_object_spawn_bss_004AC630[0], 2);
    ItemObj_InitSlot(&item_object_spawn_bss_004AC630[1], 2);
    ItemObj_InitSlot(&item_object_spawn_bss_004AC630[2], 2);
    ItemObj_InitSlot(&item_object_spawn_bss_004AC630[3], 2);
}

s32 Item_GetCategory(s32 item_id) {
    if ((item_id >= 0) && (item_id < 0x64)) {
        return 0;
    }

    if ((item_id >= 0x64) && (item_id < 0x320)) {
        return 1;
    }

    if ((item_id >= 0x320) && (item_id < 0x400)) {
        return 2;
    }

    return -1;
}

ItemDefinition *Item_GetData(s16 item_id) {
    if (item_defs && item_id > 0 && item_id <= 0x3FF) {
        return &item_defs[item_id];
    }

    return NULL;
}

ItemDefinition *Item_GetTable(void) {
    return item_defs;
}

static inline ItemDefinition *Item_GetDataInline(s16 item_id) {
    if (item_defs != NULL && item_id > 0 && item_id < 0x400) {
        return &item_defs[item_id];
    }

    return NULL;
}

void Item_LoadTables(MemPool *pool) {
    u32 size;
    ItemOverlayFile **hdr;
    ItemOverlayFile *file;
    ItemOverlay *rec;
    u32 i;
    ItemDefinition *def;
    s16 unused_id;

    size = 0;
    Arc_LoadFile(FILE_ITEM_OVERLAY, pool, &hdr, &size);
    file = *hdr;
    rec = (ItemOverlay *)(file + 1);
    for (i = 0; i < file->count; i++, rec++) {
        def = Item_GetDataInline(rec->id);
        if (def != NULL) {
            switch (def->category) {
            case 0:
                break;
            case 1:
                def->weight = rec->weight;
                def->price = rec->unk_08;
                def->sell_price = rec->unk_3D;
                def->effect_id[0] = rec->effect_id[0];
                def->effect_id[1] = rec->effect_id[1];
                def->effect_value[0] = rec->effect_value[0];
                def->effect_value[1] = rec->effect_value[1];
                def->armour.resist[0] = rec->status[0];
                def->armour.resist[1] = rec->status[1];
                def->armour.resist[2] = rec->status[2];
                def->armour.resist[3] = rec->status[3];
                def->armour.resist[4] = rec->status[4];
                def->armour.resist[5] = rec->status[5];
                def->armour.stat_bonus[0] = rec->unk_18[0];
                def->armour.stat_bonus[1] = rec->unk_18[1];
                def->armour.stat_bonus[2] = rec->unk_18[2];
                def->armour.stat_bonus[3] = rec->unk_18[3];
                def->armour.stat_bonus[4] = rec->unk_18[4];
                def->armour.stat_bonus[5] = rec->unk_18[5];
                def->armour.stat_bonus[6] = rec->unk_18[6];
                def->armour.stat_bonus[7] = rec->unk_18[7];
                def->max_durability = rec->max_durability;
                def->repair_cost = rec->unk_0C;
                def->wear_divisor = rec->wear_divisor;
                def->magazine_size = rec->magazine_size;
                def->armour_ex.spell_inflict[0] = rec->spell_inflict[0];
                def->armour_ex.spell_inflict[1] = rec->spell_inflict[1];
                def->armour_ex.spell_inflict[2] = rec->spell_inflict[2];
                def->armour_ex.spell_inflict[3] = rec->spell_inflict[3];
                def->armour_ex.spell_inflict[4] = rec->spell_inflict[4];
                def->armour_ex.spell_inflict[5] = rec->spell_inflict[5];
                def->armour_ex.defense[0] = rec->defense[0];
                def->armour_ex.defense[1] = rec->defense[1];
                def->armour_ex.defense[2] = rec->defense[2];
                def->armour_ex.defense[3] = rec->defense[3];
                def->armour_ex.defense[4] = rec->defense[4];
                def->armour_ex.defense[5] = rec->defense[5];
                def->armour_ex.cast_delay = rec->cast_delay;
                def->armour_ex.mp_cost = rec->mp_cost;
                def->armour_ex.unk_57 = rec->unk_3C;
                if (def->armour_ex.unk_57 == 0) {
                    def->armour_ex.unk_57 = 1;
                }

                break;
            case 2:
                def->weight = rec->weight;
                def->price = rec->unk_08;
                def->sell_price = rec->unk_3D;
                def->effect_id[0] = rec->effect_id[0];
                def->effect_id[1] = rec->effect_id[1];
                def->effect_value[0] = rec->effect_value[0];
                def->effect_value[1] = rec->effect_value[1];
                def->weapon.unk_26 = rec->unk_18[0];
                def->weapon.unk_28 = rec->unk_18[1];
                def->weapon.inflict[0] = rec->status[0];
                def->weapon.inflict[1] = rec->status[1];
                def->weapon.inflict[2] = rec->status[2];
                def->weapon.inflict[3] = rec->status[3];
                def->weapon.inflict[4] = rec->status[4];
                def->weapon.inflict[5] = rec->status[5];
                def->weapon.attack[0] = rec->unk_18[2];
                def->weapon.attack[1] = rec->unk_18[3];
                def->weapon.attack[2] = rec->unk_18[4];
                def->weapon.attack[3] = rec->unk_18[5];
                def->weapon.attack[4] = rec->unk_18[6];
                def->weapon.attack[5] = rec->unk_18[7];
                def->max_durability = rec->max_durability;
                def->repair_cost = rec->unk_0C;
                def->wear_divisor = rec->wear_divisor;
                def->magazine_size = rec->magazine_size;
                break;
            }
        }
    }
}

s32 Item_LoadTableB(MemPool *pool) {
    u32 size;
    u32 **hdr;
    u32 *file;
    s32 body;

    Arc_LoadFile(FILE_ITEM_TABLE, pool, &hdr, &size);
    file = *hdr;
    switch (file[0]) {
    case 0x4D505449:
        body = (s32)file + 0x10;
        item_defs = (ItemDefinition *)(body + 0x10 + ((*(u32 *)(body + 0xC) + 0xF) & ~0xF));
        break;
    }

    return 0;
}
