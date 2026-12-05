#include "game/player.h"
#include "game/item.h"
#include "game/save.h"
#include "sdk/string.h"
#include "game/item_id.h"

/* Called above its definition; its callers disagree, so no header has it. */
void Inventory_ChangeCount(s32 item_id_in, s32 delta, s32 durability);

void Inventory_AddCunes(s16 amount) {
    Inventory_ChangeCount(ITEM_CUNES, amount, 0);
}

static inline s32 Inventory_CountRoundsInline(s16 item_id) {
    ItemDefinition *items = Item_GetTable();
    PlayerData *pd = PlayerData_Get();

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return 0;
    }

    if (items[item_id].category == 0 && items[item_id].use.use_type == 5) {
        return pd->inventory[item_id].rounds +
               pd->inventory[item_id].count * items[item_id].use.rounds_per_unit;
    }

    return 0;
}

void Inventory_Consume(s16 item_id, u8 rounds) {
    ItemDefinition *items = Item_GetTable();
    PlayerData *pd = PlayerData_Get();
    s32 left;

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return;
    }

    if (items[item_id].category == 0 && items[item_id].use.use_type == 5 &&
            items[item_id].use.rounds_per_unit > 0) {
        if (rounds != 0) {
            left = Inventory_CountRoundsInline(item_id) - rounds;
            if (left < 0) {
                left = 0;
            }

            pd->inventory[item_id].count = left / items[item_id].use.rounds_per_unit;
            pd->inventory[item_id].rounds = left % items[item_id].use.rounds_per_unit;
            Inventory_Recount();
        }
    }
}

s32 Inventory_CountRounds(s16 item_id) {
    ItemDefinition *items = Item_GetTable();
    PlayerData *pd = PlayerData_Get();

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return 0;
    }

    if (items[item_id].category == 0 && items[item_id].use.use_type == 5) {
        return pd->inventory[item_id].rounds +
               pd->inventory[item_id].count * items[item_id].use.rounds_per_unit;
    }

    return 0;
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

static inline InventoryEntry *Inventory_GetEntryInline(s16 item_id) {
    PlayerData *pd = PlayerData_Get();

    if (item_id >= 0 && item_id < ITEM_MAX) {
        return &pd->inventory[item_id];
    }

    return NULL;
}

void Inventory_Give(s32 item_id_in) {
    ItemDefinition *items = Item_GetTable();
    s16 item_id = item_id_in;
    s32 durability = 0;

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return;
    }

    switch (items[item_id].category) {
    case 0:
        break;
    case 1:
        durability = items[item_id].max_durability;
        break;
    case 2:
        durability = items[item_id].max_durability;
        break;
    }

    Inventory_ChangeCount(item_id_in, 1, durability);
    if (items[item_id].category != 2) {
        return;
    }

    if (ItemType_GetRangedKindInline(items[item_id].type) == 1) {
        InventoryEntry *entry = Inventory_GetEntryInline(item_id);

        entry->rounds = items[item_id].magazine_size;
    }
}

static inline s32 Inventory_CanCarryInline(s16 item_id) {
    PlayerData *pd = PlayerData_Get();
    s32 count;

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return 0;
    }

    count = pd->inventory[item_id].count + 1;

    return !(count < 0) && count < 100;
}

s32 Inventory_CanCarry(s32 item_id_in) {
    s16 item_id = (s16)item_id_in;
    /* kept for the match: removing it changes the code */
    ItemDefinition *items = Item_GetTable();

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return 0;
    }

    return Inventory_CanCarryInline(item_id);
}

void Inventory_ChangeCount(s32 item_id_in, s32 delta, s32 durability) {
    PlayerData *pd;
    ItemDefinition *items;
    s16 item_id;

    pd = PlayerData_Get();
    items = Item_GetTable();
    item_id = item_id_in;
    if (item_id < 0 || item_id >= ITEM_MAX) {
        return;
    }

    Save_SetItemBit(item_id_in);
    pd->inventory[item_id].durability = durability;
    pd->inventory[item_id].count += (u8)delta;
    if (pd->inventory[item_id].count <= 0) {
        pd->inventory[item_id].count = 0;
    }

    if (pd->inventory[item_id].count > 99) {
        pd->inventory[item_id].count = 99;
    }

    if (pd->inventory[item_id].count == 0) {
        memset(&pd->inventory[item_id], 0, sizeof(pd->inventory[item_id]));
        pd->inventory[item_id].durability = 0;
        pd->inventory[item_id].wear = 0;
        if (items[item_id].category != 0) {
            pd->inventory[item_id].rounds = 0;
        }
    }

    if (items[item_id].category == 1 || items[item_id].category == 2) {
        if (pd->inventory[item_id].count > 1) {
            pd->inventory[item_id].count = 1;
        }
    }

    Inventory_Recount();
    Player_RecalcStats(3);
    if (item_id == 1) {
        pd->summary.cunes = pd->inventory[1].count;
    }
}

s32 Inventory_GetCount(s16 item_id) {
    PlayerData *pd = PlayerData_Get();

    if (item_id < 0 || item_id >= ITEM_MAX) {
        return 0;
    }

    return pd->inventory[item_id].count;
}

s32 Inventory_CanObtain(s32 item_id, s32 with_found) {
    PlayerData *pd;
    ItemDefinition *items;
    s32 sum;
    u8 *max_count;

    pd = PlayerData_Get();
    items = Item_GetTable();
    sum = 0;
    if (item_id <= 0 || !(item_id < ITEM_MAX)) {
        return 0;
    }

    if (items[item_id].category == 0) {
        max_count = &items[item_id].use.max_count;
        if (*max_count == 0) {
            return 1;
        }

        sum += pd->inventory[item_id].count;
        sum += Inventory_GetStock(item_id);
        sum += Inventory_GetDeposit(item_id);
        if (with_found) {
            sum += MapState_CountItem(item_id);
        }

        if (sum < *max_count) {
            return 1;
        }

        return 0;
    }

    if (pd->inventory[item_id].count > 0) {
        return 0;
    }

    if (Inventory_GetStock(item_id)) {
        return 0;
    }

    if (Inventory_GetDeposit(item_id)) {
        return 0;
    }

    if (with_found && MapState_CountItem(item_id)) {
        return 0;
    }

    return 1;
}
