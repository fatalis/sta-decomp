#include "game/vu0.h"

f32 Vec_DistSqXZ_2_0015DEB0(Vec *a, Vec *b) {
    Vec r;
    VU0_DIST_SQ_XZ(&r, a, b);
    return r.z;
}

f32 Vec_DistXZ_2_0015DEE0(Vec *a, Vec *b) {
    Vec r;
    VU0_DIST_XZ(&r, a, b);
    return r.x;
}

f32 Vec_DistSq_3_0015DF20(Vec *a, Vec *b) {
    Vec r;
    VU0_DIST_SQ(&r, a, b);
    return r.z;
}

f32 Vec_DistB_3_0015DF50(Vec *a, Vec *b) {
    Vec r;
    VU0_DIST(&r, a, b);
    return r.x;
}
