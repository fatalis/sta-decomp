#include "game/item.h"

u16 Item_GetType(s16 item_id) {
    ItemDefinition *items = Item_GetTable();

    if (item_id == -1) {
        return 0;
    }

    return items[item_id].type;
}
