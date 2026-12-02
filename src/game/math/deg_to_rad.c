#include "common.h"

f32 DegToRad(f32 deg) {
    f32 zero = 0.0f;

    return (deg != zero) ? DEG_TO_RAD * deg : zero;
}
