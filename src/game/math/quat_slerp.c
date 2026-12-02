#include "common.h"
#include "game/libvu0.h"
#include "sdk/math.h"

/* FLT_EPSILON (2^-23) as a double constant: the test below is a double compare */
#define EPSILON 1.1920928955078125e-07

/* Compiled after glow.c (config/game_cflags.txt): the float to double conversion reuses the
 * argument registers its double division leaves. */
void Quat_Slerp(Vec *out, Vec *a, Vec *b, f32 t) {
    Vec qa;
    Vec qb;
    f32 angle, inv_sin, wa, wb;

    if (!(EPSILON > fabs(sinf(a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w)))) {
        sceVu0CopyVector(&qa, a);
        sceVu0CopyVector(&qb, b);
        angle = acosf(qa.x * qb.x + qa.y * qb.y + qa.z * qb.z + qa.w * qb.w);
        inv_sin = 1.0f / sinf(angle);
        wa = sinf((1.0f - t) * angle);
        wb = sinf(t * angle);
        out->x = inv_sin * (qa.x * wa + qb.x * wb);
        out->y = inv_sin * (qa.y * wa + qb.y * wb);
        out->z = inv_sin * (qa.z * wa + qb.z * wb);
        out->w = inv_sin * (qa.w * wa + qb.w * wb);
    }
}
