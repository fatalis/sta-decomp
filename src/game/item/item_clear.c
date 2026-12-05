#include "game/save.h"
#include "game/item_id.h"

static inline StockEntry *Inventory_GetSlotInline(s16 item_id) {
    if (0 > item_id || item_id >= ITEM_MAX) {
        return NULL;
    }

    return &save_data->stock[item_id];
}

void Item_ClearNewFlag(s16 item_id) {
    StockEntry *slot = Inventory_GetSlotInline(item_id);

    if (slot != NULL && slot->stock != 0) {
        if (slot->state == 1 || slot->state == 3) {
            slot->stock = 0;
            slot->durability = 0;
            slot->wear = 0;
            slot->rounds = 0;
            slot->deposit = 0;
            slot->state = 0;
        }
    }
}
