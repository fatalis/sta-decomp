#include "game/map.h"

s32 Map_RaycastNearest(CollSegment *ray, u8 a1, s32 a2, CollHit *out) {
    s32 found[2];
    CollHit best[2];
    CollHit cur;
    s32 i;
    s32 j;
    s32 n;
    MapObjArea ***pp;
    s32 *pf;
    CollHit *pb;
    f32 min;
    CollHit *p;

    for (i = 0, pp = map_areas, pf = found, pb = best; i < 2; i++, pp++, pf++, pb++) {
        if (*pp == 0 || ((**pp)->flags.b & 1) == 0) {
            *pf = 0;
            continue;
        }
        min = 100000.0f;
        n = 0;
        for (j = 0; j < (**pp)->entry_count; j++) {
            if (MapColl_RayCast(**pp, &cur, ray, j, a1, a2) != 0 && cur.contact[0][3] < min) {
                n++;
                min = cur.contact[0][3];
                *pb = cur;
            }
        }
        *pf = n > 0;
    }
    if (found[0] != 0 && found[1] != 0) {
        p = &best[0];
        if (best[1].contact[0][3] < best[0].contact[0][3]) {
            p = &best[1];
        }
        *out = *p;
    } else if (found[0] != 0) {
        *out = best[0];
    } else if (found[1] != 0) {
        *out = best[1];
    }
    return found[0] != 0 || found[1] != 0;
}
