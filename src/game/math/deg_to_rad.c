#include "types.h"

f32 DegToRad(f32 deg) {
    f32 zero = 0.0f;

    return (deg != zero) ? 0.01745f * deg : zero;
}
