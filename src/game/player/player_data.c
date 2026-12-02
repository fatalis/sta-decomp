#include "game/player.h"

InventoryEntry *PlayerData_GetEquipEntry(void) {
    PlayerData *pd = PlayerData_Get();
    s16 item_id;

    if (pd->flags.b & 1) {
        item_id = pd->equip[EQUIP_WEAPON_L];
    } else {
        item_id = pd->equip[EQUIP_WEAPON_R];
    }

    if (item_id >= 0 && item_id <= 0x3FF) {
        return &pd->inventory[item_id];
    }

    return NULL;
}
