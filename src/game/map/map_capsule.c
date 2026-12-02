#include "sdk/libvu0.h"
#include "game/map.h"

s32 Map_RaycastCapsule(Vec *start, Vec *end, u8 mask, s32 first_hit, CollHit *out) {
    s32 found[2];
    CollHit hits[2];
    Vec seg[2];
    s32 i;
    CollHit *nearest;

    if (mask == 0) {
        return 0;
    }
    sceVu0CopyVector(&seg[0], start);
    sceVu0CopyVector(&seg[1], end);
    for (i = 0; i < 2; i++) {
        MapObjArea **handle = map_areas[i];

        if (handle == 0 || !(((*handle)->flags.b) & 1)) {
            found[i] = 0;
        } else {
            found[i] = MapColl_CapsuleCastAll(*handle, &hits[i], seg, mask, first_hit);
        }
    }
    if (found[0] && found[1]) {
        nearest = &hits[0];
        if (hits[1].contact[0][3] < hits[0].contact[0][3]) {
            nearest = &hits[1];
        }
        *out = *nearest;
    } else if (found[0]) {
        *out = hits[0];
    } else if (found[1]) {
        *out = hits[1];
    }
    return found[0] || found[1];
}
