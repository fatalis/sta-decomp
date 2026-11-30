#include "game/vu0.h"

f32 Mtx_MaxAxisScale_2_00171550(Vec *m) {
    Vec r;
    VU0_MAX_AXIS_SCALE(&r, m);
    return r.x;
}
