#include "game/vu0.h"
#include "game/entity.h"

f32 Vec_Distance(Vec *a, Vec *b) {
    Vec dist;

    VU0_DIST(&dist, a, b);

    return dist.x;
}
