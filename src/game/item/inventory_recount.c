#include "game/item.h"
#include "game/player.h"

u16 Item_GetType(s16 item_id) {
    ItemDefinition *items = Item_GetTable();

    if (item_id == -1) {
        return 0;
    }

    return items[item_id].type;
}

void Inventory_Recount(void) {
    ItemDefinition *items;
    PlayerData *pd;
    s32 i;
    s32 item_id;

    items = Item_GetTable();
    pd = PlayerData_Get();
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        item_id = pd->equip[i];
        if ((u32)(item_id + 1) > 1) {
            if (i == 9 && items[item_id].category == 0 && items[item_id].use.use_type == 5) {
                if (pd->inventory[item_id].count <= 0 && pd->inventory[item_id].rounds <= 0) {
                    pd->equip[i] = -1;
                }
            } else if (pd->inventory[item_id].count <= 0) {
                pd->equip[i] = -1;
            }
        }
    }
}
