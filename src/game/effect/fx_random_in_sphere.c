#include "common.h"
#include "sdk/math.h"
#include "game/core.h"

static inline f32 Fx_RandomOffset(void) {
    return (1.0f / 65535.0f) * (f32)(u32)(Rand_Next() & 0xFFFF) - 0.5f;
}

void Fx_RandomInSphere(Vec *out, f32 radius, f32 exponent) {
    f32 x, y, z;
    f32 len_sq;
    f32 scale;
    f32 radius_sq = radius * radius;
    f32 diameter = 2.0f * radius;

    do {
        x = diameter * Fx_RandomOffset();
        y = diameter * Fx_RandomOffset();
        z = diameter * Fx_RandomOffset();
        len_sq = x * x + y * y + z * z;
    } while (len_sq > radius_sq + 0.01f);
    if (exponent != 1.0f && !(radius <= 0.01f)) {
        scale = powf(sqrtf(len_sq) / radius, exponent);
        x *= scale;
        y *= scale;
        z *= scale;
    }
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 0.0f;
}
