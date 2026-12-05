#include "game/item.h"
#include "game/player.h"
#include "game/item_id.h"

void Equip_SetSlot(s32 slot, s16 item_id) {
    PlayerData *pd = PlayerData_Get();

    Equip_Assign(pd->equip, slot, item_id);
    Player_RecalcStats(3);
}

void Equip_Assign(s16 *slots, s32 slot, s16 id) {
    ItemDefinition *items = Item_GetTable();
    s32 cur;

    if (slot < 0 || slot >= 10) {
        return;
    }

    if (slots == NULL) {
        return;
    }

    if (slot >= 2) {
        if (id == slots[slot]) {
            slots[slot] = -1;
        } else {
            slots[slot] = id;
        }

        return;
    }

    cur = slots[slot];
    if (id == -1 || id == cur) {
        if (cur <= 0) {
            return;
        }

        if (ItemType_IsTwoHandedInline(items[cur].type)) {
            slots[slot] = -1;
            slots[!slot] = -1;
        } else {
            slots[slot] = -1;
        }

        return;
    }

    if (ItemType_IsTwoHandedInline(items[id].type)) {
        slots[slot] = id;
        slots[!slot] = id;

        return;
    }

    if (cur > 0 && ItemType_IsTwoHandedInline(items[cur].type)) {
        slots[slot] = -1;
        slots[!slot] = -1;
    }

    slots[slot] = id;
    if (slots[!slot] == id) {
        slots[!slot] = -1;
    }
}

s32 Equip_IsStatusImmune(s32 status) {
    ItemDefinition *items = (ItemDefinition *)Item_GetTable();
    s32 i;
    s16 item_id;

    for (i = 2; i <= 8; i++) {
        item_id = Equip_SlotItemInline(i);
        if (item_id > 0 && items[item_id].category == 1) {
            switch (status) {
            case 0:
                if (items[item_id].armour.resist[0] >= 100) {
                    return 1;
                }

                break;
            case 1:
                if (items[item_id].armour.resist[1] >= 100) {
                    return 1;
                }

                break;
            case 2:
                if (items[item_id].armour.resist[2] >= 100) {
                    return 1;
                }

                break;
            case 3:
                if (items[item_id].armour.resist[4] >= 100) {
                    return 1;
                }

                break;
            case 4:
                if (items[item_id].armour.resist[3] >= 100) {
                    return 1;
                }

                break;
            case 5:
                if (items[item_id].armour.resist[5] >= 100) {
                    return 1;
                }

                break;
            }
        }
    }

    return 0;
}
