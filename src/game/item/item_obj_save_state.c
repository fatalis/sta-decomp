#include "obj3d.h"
#include "game/map_object_records.h"


typedef struct {
    s16 otherCounts[2];
    s16 counts[2];
    Obj3D *objects[2][16];
} ItemObjectPool;

extern MapObjArea **gMapSbss_00201E88[2];
extern volatile ItemObjectPool gItemObjectSpawnBss_004AC5A0;
void MapState_OffsetObjects_0_001A9810(s32);
void MapState_SetObjectPos_0_001A9A20(s32, s32, s16, Vec *, Vec *);

void ItemObj_SaveState_1_001AE510(void) {
    MapObjArea *map;
    s32 index;
    s32 bank;
    MapObjArea ***maps;

    maps = gMapSbss_00201E88;
    for (bank = 0; bank < 2; bank++) {
        if (maps[bank] != NULL && (map = *maps[bank]) != NULL && (map->x1D8b & 1)) {
            MapState_OffsetObjects_0_001A9810(map->id);
            for (index = 0; index < gItemObjectSpawnBss_004AC5A0.counts[bank]; index++) {
                Obj3D *item = gItemObjectSpawnBss_004AC5A0.objects[bank][index];
                if (item->x9C != -1) {
                    MapState_SetObjectPos_0_001A9A20(map->id, index, item->x9C,
                                                      &item->x40, &item->x50);
                }
            }
        }
    }
}
