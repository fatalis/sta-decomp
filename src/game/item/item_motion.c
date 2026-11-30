#include "common.h"
#include "game/item.h"

ItemDefinition *Item_GetTable_1_001AFC90(void);

u16 Item_GetMotionId_0_001CC390(s16 i)
{
    ItemDefinition *e = Item_GetTable_1_001AFC90();
    if (i >= 0 && i <= 0x3FF)
        return e[i].x4;
    return 0;
}
