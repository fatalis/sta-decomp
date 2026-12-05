#include "game/vu0.h"
#include "common.h"
#include "game/math.h"

f32 Vec_DistSqXZ(Vec *a, Vec *b) {
    Vec r;

    VU0_DIST_SQ_XZ(&r, a, b);

    return r.z;
}

f32 Vec_DistXZ(Vec *a, Vec *b) {
    Vec r;

    VU0_DIST_XZ(&r, a, b);

    return r.x;
}

f32 Vec_DistSq(Vec *a, Vec *b) {
    Vec r;

    VU0_DIST_SQ(&r, a, b);

    return r.z;
}

f32 Vec_DistB(Vec *a, void *b) {
    Vec r;

    VU0_DIST(&r, a, b);

    return r.x;
}

f32 Lerpf(f32 a, f32 b, f32 t) {
    return a + (t * (b - a));
}
