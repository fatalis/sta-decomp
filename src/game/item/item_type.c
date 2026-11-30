#include "common.h"
#include "game/item.h"

ItemDefinition *Item_GetTable_1_001AFC90(s16 i);

u16 Item_GetType_0_001CCDE0(s16 i)
{
    ItemDefinition *e = Item_GetTable_1_001AFC90(i);
    if (i == -1)
        return 0;
    return e[i].x20;
}
