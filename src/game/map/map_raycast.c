#include "game/map.h"

s32 Map_RaycastNearest(CollSegment *ray, u8 mask, s32 first_hit, CollHit *out) {
    s32 found[2];
    CollHit best[2];
    CollHit cur;
    s32 i;
    s32 j;
    s32 count;
    MapObjArea ***handle;
    s32 *found_p;
    CollHit *best_p;
    f32 min;
    CollHit *nearest;

    for (i = 0, handle = map_areas, found_p = found, best_p = best; i < 2;
            i++, handle++, found_p++, best_p++) {
        if (*handle == 0 || ((**handle)->flags.b & 1) == 0) {
            *found_p = 0;
            continue;
        }
        min = 100000.0f;
        count = 0;
        for (j = 0; j < (**handle)->entry_count; j++) {
            if (MapColl_RayCast(**handle, &cur, ray, j, mask, first_hit) != 0 &&
                    cur.contact[0][3] < min) {
                count++;
                min = cur.contact[0][3];
                *best_p = cur;
            }
        }
        *found_p = count > 0;
    }
    if (found[0] != 0 && found[1] != 0) {
        nearest = &best[0];
        if (best[1].contact[0][3] < best[0].contact[0][3]) {
            nearest = &best[1];
        }
        *out = *nearest;
    } else if (found[0] != 0) {
        *out = best[0];
    } else if (found[1] != 0) {
        *out = best[1];
    }
    return found[0] != 0 || found[1] != 0;
}
