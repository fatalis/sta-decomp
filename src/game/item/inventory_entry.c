#include "game/item.h"
#include "game/player.h"

InventoryEntry *Inventory_GetEntry(s16 item_id) {
    PlayerData *pd = PlayerData_Get();

    if (item_id >= 0 && item_id <= 0x3FF) {
        return &pd->inventory[item_id];
    }
    return NULL;
}
