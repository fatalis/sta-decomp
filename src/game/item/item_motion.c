#include "game/item.h"

s32 Item_GetMotionId(s16 item_id) {
    ItemDefinition *items = Item_GetTable();

    if (item_id >= 0 && item_id <= 0x3FF) {
        return items[item_id].weight;
    }
    return 0;
}
