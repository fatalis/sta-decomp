#ifndef GAME_ITEM_H
#define GAME_ITEM_H

#include "common.h"
#include "game/core.h"
#include "obj3d.h"
#include "game/libvu0.h"
#include "game/map_object_records.h"
#include "game/item_id.h"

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
    u16 unk_08;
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
    u8 unk_08;
    u8 max_durability;
    u8 wear_divisor;
    u8 magazine_size;
    u8 unk_0C;
    u8 cast_delay;
    u16 mp_cost;
    u8 status[6]; /* armour resist or weapon inflict */
    u8 pad_16[2];
    u16 stats[8]; /* armour: stat_bonus[8]; weapon: two unread values, then attack[6] */
    u8 spell_inflict[6];
    u8 pad_2E[2];
    u16 defense[6];
    u8 spell_damage_div;
    u8 unk_3D;
    u8 pad_3E[2];
} ItemOverlay;

void Inventory_Consume(s16 item_id, u8 rounds);
void Inventory_Give(s32 item_id_in);
void Shop_ApplyTransaction(void);
s32 Inventory_CountRounds(s16 item_id);
void Inventory_Recount(void);
void Inventory_AddCunes(s16 amount);
void ItemMdl_Update(void);
Obj3D *ItemObj_AllocSlot(s16 id, u8 side);
void ItemObj_BindCaps(void);
void ItemObj_FreeAll(void);
void ItemObj_Draw(void);
Obj3D *ItemObj_FindPickTarget(void);
void ItemObj_Init(void);
void ItemObj_PickUp(Obj3D *o);
void ItemObj_ResetAll(void);
void ItemObj_SaveState(void);
void ItemObj_UpdateAll(f32 dt);
s32 ItemType_IsTwoHanded(s32 type);
void Item_ClearNewFlag(s16 item_id);
s32 Item_GetCategory(s32 item_id);
s32 Item_IsDurabilityLow(s32 item_id, s32 in_stock);
void Item_LoadTables(struct MemPool *pool);
s32 Inventory_CanObtain(s32 item_id, s32 with_found);
s32 Inventory_GetCount(s16 item_id);
s32 ItemMdl_SetTransform(s32 area_id, u16 map_item_id_in, Vec *pos);
void ItemObj_FreeOwned(MapObjArea **area);
s32 ItemObj_OffsetAll(s32 area_id, u16 map_item_id, Vec *out);
void ItemObj_SetPools(struct MemPool *pool, struct MdlPool *models);
Obj3D *ItemObj_SpawnAt(s16 id, Vec *pos, Vec *rot);
void ItemObj_Free(Obj3D *o);
void ItemObj_GetScale(Obj3D *o, Vec *out);
void ItemObj_GetMatrix(Obj3D *o, Mtx *out);
Obj3D *ItemObj_SpawnFromMap(struct MapObjArea **area, s16 id, Vec *pos, Vec *rot, s16 slot);
Obj3D *ItemObj_SpawnFromSource(MapObjArea **area, MapItem *item, u16 slot, Vec *offset);
void ItemObj_DropToGround(MapObjArea **area, Obj3D *obj, MapObjArea *unused);
void ItemObj_UpdateTransforms(Vec *delta);
void Item_GetStatBlock(ItemDefinition *out, s16 item_id, u8 durability);
ItemDefinition *Item_GetTable(void);
ItemDefinition *Item_GetData(s16 item_id);
s32 Item_LoadTableB(struct MemPool *pool);

extern ItemDefinition *item_defs;
extern Obj3D *item_mdl_pending; /* the item object whose model ItemMdl_Update loads */
extern MemPool *item_mem_pool; /* the pool the item resources load into */

/* The item model load (item_mdl_load): ItemMdl_Update reads the model of the item
 * object in front through task (size bytes into buf, copied so far), decompresses it
 * (lz_started), loads its textures (tex) and sets loaded. */
typedef struct {
    s32 loaded;
    struct ResTask *task;
    s32 size;
    s32 copied;
    MemPoolBlock *buf;
    MdlRes **tex;
    s32 lz_started;
    s32 pad_1C;
} ItemLoad;

extern ItemLoad item_mdl_load;

/* The item objects' spawn lists (item_spawn_lists), per side: the high-water
 * mark of item_objs_map[side] and the objects listed by ItemObj_Spawn* (count of
 * them in list). */
typedef struct {
    s16 pool_used[2];
    s16 count[2];
    Obj3D *list[2][16];
} ItemSpawnLists;

extern volatile ItemSpawnLists item_spawn_lists;

void ItemObj_SetRotation(Obj3D *o, s32 anim);
void ItemObj_SetAnim(Obj3D *o, s32 anim);
s32 ItemObj_FindGround(struct MapObjArea **area, Vec *pos, f32 *out);
Obj3D *ItemObj_Drop(struct MapObjArea **owner, s16 id, Vec *pos, Vec *rot, s32 ground, s32 rel);
Obj3D *ItemObj_SpawnThrown(struct MapObjArea **area, s16 id, Vec *pos, Vec *rot, Vec *offset);
s32 Inventory_CanCarry(s32 item_id_in);
s32 Item_GetWeight(s16 item_id);
s32 ItemType_GetRangedKind(s32 type);
s32 ItemType_IsBow(s32 type);
s32 ItemType_IsFullAuto(s32 type);
s32 ItemType_IsSniperRifle(s32 type);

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

extern struct MdlPool *item_mdl_pool;
extern struct Obj3D *item_event_obj;
extern s32 item_mdl_cancel;
#endif
