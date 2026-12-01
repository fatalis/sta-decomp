#include "game/map.h"
#include "m2c.h"
#include "game/map_object.h"

MapObjArea *MapObj_Find(s32 id) {
    s32 active;
    s32 active2;
    MapObjArea *a;
    MapObjArea *a2;
    MapObjArea *r;

    r = NULL;
    if (map_areas[0] != NULL) {
        active = ((*map_areas[0])->flags.b & 1) != 0;
    } else {
        active = 0;
    }
    if (active != 0) {
        a = *map_areas[0];
        if (a->id == id) {
            r = a;
        }
    }
    active2 = 0;
    if (map_areas[1] != NULL) {
        active2 = ((*map_areas[1])->flags.b & 1) != 0;
    }
    if (active2 != 0) {
        a2 = *map_areas[1];
        if (a2->id == id) {
            r = a2;
        }
    }
    return r;
}
