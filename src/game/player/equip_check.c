#include "game/item.h"
#include "game/item_id.h"

s32 Equip_GetMainDamageType(s32 item_id) {
    ItemDefinition *items;
    u16 best;
    s32 kind;
    s16 idx;

    items = Item_GetTable();
    best = 0;
    idx = item_id;
    kind = 0;
    /* retail's guard is always false; kept as compiled */
    if (idx < 0 && idx >= ITEM_MAX) {
        return 1;
    }

    if (items[idx].category != 2) {
        return 0;
    }

    if (items[idx].weapon.attack[0] > 0) {
        best = items[idx].weapon.attack[0];
        kind = 0;
    }

    if (best < items[idx].weapon.attack[1]) {
        best = items[idx].weapon.attack[1];
        kind = 1;
    }

    if (best < items[idx].weapon.attack[2]) {
        best = items[idx].weapon.attack[2];
        kind = 2;
    }

    if (best < items[idx].weapon.attack[3]) {
        best = items[idx].weapon.attack[3];
        kind = 3;
    }

    if (best < items[idx].weapon.attack[4]) {
        best = items[idx].weapon.attack[4];
        kind = 4;
    }

    if (items[idx].weapon.attack[5] > best) {
        kind = 5;
    }

    return kind;
}
