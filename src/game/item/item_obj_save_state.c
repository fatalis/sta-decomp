#include "game/map.h"
#include "obj3d.h"
#include "game/item.h"
#include "game/map_object_records.h"
#include "game/save.h"

void ItemObj_SaveState(void) {
    MapObjArea *map;
    s32 index;
    s32 bank;
    MapObjArea ***maps;

    maps = map_areas;
    for (bank = 0; bank < 2; bank++) {
        if (maps[bank] != NULL && (map = *maps[bank]) != NULL && (map->flags.b & 1)) {
            MapState_OffsetObjects(map->id);
            for (index = 0; index < item_object_spawn_bss_004AC5A0.count[bank]; index++) {
                Obj3D *item = item_object_spawn_bss_004AC5A0.list[bank][index];

                if (item->item_id != -1) {
                    MapState_SetObjectPos(map->id, index, item->item_id, &item->pos, &item->rot);
                }
            }
        }
    }
}
