#include "sdk/libvu0.h"
#include "game/map.h"

s32 Map_RaycastCapsule(Vec *a0, Vec *a1, u8 a2, s32 a3, CollHit *out) {
    s32 res[2];
    CollHit m[2];
    Vec seg[2];
    s32 i;
    CollHit *p;

    if (a2 == 0) {
        return 0;
    }
    sceVu0CopyVector(&seg[0], a0);
    sceVu0CopyVector(&seg[1], a1);
    for (i = 0; i < 2; i++) {
        MapObjArea **q = map_areas[i];

        if (q == 0 || !(((*q)->flags.b) & 1)) {
            res[i] = 0;
        } else {
            res[i] = MapColl_CapsuleCastAll(*q, &m[i], seg, a2, a3);
        }
    }
    if (res[0] && res[1]) {
        p = &m[0];
        if (m[1].contact[0][3] < m[0].contact[0][3]) {
            p = &m[1];
        }
        *out = *p;
    } else if (res[0]) {
        *out = m[0];
    } else if (res[1]) {
        *out = m[1];
    }
    return res[0] || res[1];
}
