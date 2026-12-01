#include "game/item.h"

typedef struct { char pad[0xA0]; InventoryEntry e[0x400]; } T;
void * PlayerData_Get_2_001C9BA0(void);

InventoryEntry *Inventory_GetEntry_1_001CC3F0(s16 i)
{
    T *t = PlayerData_Get_2_001C9BA0();
    if (i >= 0 && i <= 0x3FF)
        return &t->e[i];
    return NULL;
}
