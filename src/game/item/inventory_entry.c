#include "game/player.h"
#include "game/item.h"

s32 Item_GetWeight(s16 item_id) {
    ItemDefinition *items = Item_GetTable();

    if (item_id >= 0 && item_id < ITEM_MAX) {
        return items[item_id].weight;
    }

    return 0;
}

InventoryEntry *Inventory_GetEntry(s16 item_id) {
    PlayerData *pd = PlayerData_Get();

    if (item_id >= 0 && item_id < ITEM_MAX) {
        return &pd->inventory[item_id];
    }

    return NULL;
}
