#include "common.h"
#include "sdk/math.h"
f32 Vec_YawAngle_2_0013FC10(Vec *v) {
    f32 a = atan2f(v->x, v->z) + PI;
    return WRAP(a);
}
