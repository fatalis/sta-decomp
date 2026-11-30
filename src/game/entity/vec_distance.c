#include "game/vu0.h"

f32 Vec_Distance_3_00146940(Vec *a, Vec *b) {
    Vec r;
    VU0_DIST(&r, a, b);
    return r.x;
}
