#ifndef GAME_ITEM_H
#define GAME_ITEM_H

#include "common.h"
#include "game/core.h"
#include "game/item_id.h"
#include "game/libvu0.h"
#include "game/map_object_records.h"
#include "obj3d.h"

/* ItemDefinition.category: which union the record uses. */
typedef enum ItemCategory {
    ITEM_CATEGORY_CONSUMABLE = 0, /* consumable or key */
    ITEM_CATEGORY_ARMOUR = 1, /* armour, ring or accessory */
    ITEM_CATEGORY_WEAPON = 2 /* weapon */
} ItemCategory;

/* One entry of the item table (Item_GetTable), indexed by item id. Category 0 items use `use`,
 * equipment (categories 1 and 2) the effect ids and `armour` or `weapon`. */
typedef struct ItemDefinition {
    u8 pad_00[4];
    u16 weight; /* in tenths */
    u8 price;
    u8 sell_price;
    u16 spawn_priority; /* ItemObj_AllocSlot frees objects of a lower priority to make room */
    u16 category; /* ItemCategory */
    u16 sfx;
    u8 pad_0E[2];
    MdlDrawMode draw_mode;
    u8 pad_14[0xC];
    u16 type;
    union {
        struct {
            u16 restore_hp; /* 9999 = full */
            u16 restore_mp;
            Flags8 use_flags; /* bit 0 usable, bits 1-6 cure (item status order), bit 7 buff 0 */
            Flags8 buff_flags; /* bits 0-4 buffs 1-5 */
            u8 unk_28;
            u8 use_type;
            u8 rounds_per_unit;
            u8 max_count;
        } use;
        struct {
            u8 effect_id[2];
            u8 effect_value[2];
            union {
                struct {
                    u8 resist[6];
                    u16 stat_bonus[8];
                } armour;
                struct {
                    u16 unk_26;
                    u16 unk_28;
                    u8 inflict[6];
                    u16 attack[6];
                } weapon;
            };
        };
    };
    u8 max_durability;
    u8 repair_cost;
    u8 wear_divisor;
    union {
        u8 magazine_size;
        u8 cast_wear;
    };
    union {
        struct {
            f32 attack_scale[4];
            u16 sfx;
            s8 sfx_mesh;
            u8 pad_53;
            s16 ammo_id;
            s16 shot_sfx;
        } weapon_ex;
        struct {
            u16 spell; /* rings: the effect cast */
            u16 mp_cost;
            u8 spell_inflict[6];
            u16 defense[6];
            u8 cast_delay;
            u8 spell_damage_div; /* the spell hits for the wearer's attack / this (0 loads as 1) */
            s16 sfx[2];
            s8 sfx_mesh[2][2];
        } armour_ex;
    };
    Vec model_pos;
    Vec model_rot;
    Vec model_scale;
} ItemDefinition;

/* A record of the item overlay file, copied over the matching ItemDefinition (Item_LoadTables). */
typedef struct {
    s16 id;
    u16 weight;
    u8 effect_id[2];
    u8 effect_value[2];
    u8 price;
    u8 max_durability;
    u8 wear_divisor;
    u8 magazine_size;
    u8 repair_cost;
    u8 cast_delay;
    u16 mp_cost;
    u8 status[6]; /* armour resist or weapon inflict */
    u8 pad_16[2];
    u16 stats[8]; /* armour: stat_bonus[8]; weapon: two unread values, then attack[6] */
    u8 spell_inflict[6];
    u8 pad_2E[2];
    u16 defense[6];
    u8 spell_damage_div;
    u8 sell_price;
    u8 pad_3E[2];
} ItemOverlay;

/* The item model load (item_mdl_load): ItemMdl_Update reads the model of the item
 * object in front through task (size bytes into buf, copied so far), decompresses it
 * (lz_started), loads its textures (tex) and sets loaded. */
typedef struct {
    s32 loaded;
    ResTask *task;
    s32 size;
    s32 copied;
    MemPoolBlock *buf;
    MdlRes **tex;
    s32 lz_started;
    s32 pad_1C;
} ItemLoad;

/* The item objects' spawn lists (item_spawn_lists), per side: the high-water
 * mark of item_objs_map[side] and the objects listed by ItemObj_Spawn* (count of
 * them in list). */
typedef struct {
    s16 pool_used[2];
    s16 count[2];
    Obj3D *list[2][16];
} ItemSpawnLists;

extern ItemDefinition *item_defs;
extern Obj3D *item_event_obj;
extern s32 item_mdl_cancel;
extern ItemLoad item_mdl_load;
extern Obj3D *item_mdl_pending; /* the item object whose model ItemMdl_Update loads */
extern MdlPool *item_mdl_pool;
extern MemPool *item_mem_pool; /* the pool the item resources load into */
extern volatile ItemSpawnLists item_spawn_lists;

void Inventory_AddCunes(s16 amount);
s32 Inventory_CanCarry(s32 item_id_in);
s32 Inventory_CanObtain(s32 item_id, s32 with_found);
void Inventory_Consume(s16 item_id, u8 rounds);
s32 Inventory_CountRounds(s16 item_id);
s32 Inventory_GetCount(s16 item_id);
void Inventory_Give(s32 item_id_in);
void Inventory_Recount(void);
s32 ItemMdl_SetTransform(s32 area_id, u16 map_item_id_in, Vec *pos);
void ItemMdl_Update(void);
Obj3D *ItemObj_AllocSlot(s16 id, u8 side);
void ItemObj_BindCaps(void);
void ItemObj_Draw(void);
Obj3D *ItemObj_Drop(MapObjArea **owner, s16 id, Vec *pos, Vec *rot, s32 ground, s32 rel);
void ItemObj_DropToGround(MapObjArea **area, Obj3D *obj, MapObjArea *unused);
s32 ItemObj_FindGround(MapObjArea **area, Vec *pos, f32 *out);
Obj3D *ItemObj_FindPickTarget(void);
void ItemObj_Free(Obj3D *o);
void ItemObj_FreeAll(void);
void ItemObj_FreeOwned(MapObjArea **area);
void ItemObj_GetMatrix(Obj3D *o, Mtx *out);
void ItemObj_GetScale(Obj3D *o, Vec *out);
void ItemObj_Init(void);
s32 ItemObj_OffsetAll(s32 area_id, u16 map_item_id, Vec *out);
void ItemObj_PickUp(Obj3D *o);
void ItemObj_ResetAll(void);
void ItemObj_SaveState(void);
void ItemObj_SetAnim(Obj3D *o, s32 anim);
void ItemObj_SetPools(MemPool *pool, MdlPool *models);
void ItemObj_SetRotation(Obj3D *o, s32 anim);
Obj3D *ItemObj_SpawnAt(s16 id, Vec *pos, Vec *rot);
Obj3D *ItemObj_SpawnFromMap(MapObjArea **area, s16 id, Vec *pos, Vec *rot, s16 slot);
Obj3D *ItemObj_SpawnFromSource(MapObjArea **area, MapItem *item, u16 slot, Vec *offset);
Obj3D *ItemObj_SpawnThrown(MapObjArea **area, s16 id, Vec *pos, Vec *rot, Vec *offset);
void ItemObj_UpdateAll(f32 dt);
void ItemObj_UpdateTransforms(Vec *delta);
s32 ItemType_GetRangedKind(s32 type);
s32 ItemType_IsBow(s32 type);
s32 ItemType_IsFullAuto(s32 type);
s32 ItemType_IsSniperRifle(s32 type);
s32 ItemType_IsTwoHanded(s32 type);
void Item_ClearNewFlag(s16 item_id);
s32 Item_GetCategory(s32 item_id);
ItemDefinition *Item_GetData(s16 item_id);
void Item_GetStatBlock(ItemDefinition *out, s16 item_id, u8 durability);
ItemDefinition *Item_GetTable(void);
s32 Item_GetWeight(s16 item_id);
s32 Item_IsDurabilityLow(s32 item_id, s32 in_stock);
s32 Item_LoadTableB(MemPool *pool);
void Item_LoadTables(MemPool *pool);
void Shop_ApplyTransaction(void);

static inline ItemDefinition *Item_GetDataInline(s16 item_id) {
    if (item_defs != NULL && item_id > 0 && item_id < ITEM_MAX) {
        return &item_defs[item_id];
    }

    return NULL;
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */
static inline s32 ItemType_GetRangedKindInline(s32 type) {
    switch (type) {
    case WEAPON_REVOLVER:
    case WEAPON_DERRINGER:
    case WEAPON_PISTOL:
    case WEAPON_SHOTGUN:
    case WEAPON_SNIPER_RIFLE:
    case WEAPON_GRENADE_LAUNCHER:
    case WEAPON_FLINTLOCK:
    case WEAPON_SMG:
    case WEAPON_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_PANZERFAUST:
        return 1;
    case WEAPON_BOW:
    case WEAPON_CROSSBOW:
        return 2;
    }

    return 0;
}

static inline s32 ItemType_IsTwoHandedInline(u16 type) {
    switch (type) {
    case WEAPON_GREATSWORD:
    case WEAPON_WAR_HAMMER:
    case WEAPON_GREAT_AXE:
    case WEAPON_BOW:
    case WEAPON_SHOTGUN:
    case WEAPON_SNIPER_RIFLE:
    case WEAPON_GRENADE_LAUNCHER:
    case WEAPON_SMG:
    case WEAPON_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_PANZERFAUST:
    case WEAPON_CROSSBOW:
        return 1;
    }

    return 0;
}
#endif
