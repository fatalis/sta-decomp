#include "game/math.h"
#include "sdk/math.h"

Mtx2 *Mtx2_Rotate(Mtx2 *out, f32 angle) {
    Mtx2 r;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    r.m[0] = c;
    r.m[1] = -s;
    r.m[2] = s;
    r.m[3] = c;
    *out = r;

    return out;
}

Mtx2 *Mtx2_Mul(Mtx2 *out, Mtx2 *a, Mtx2 *b) {
    Mtx2 r;

    r.m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[2];
    r.m[2] = a->m[2] * b->m[0] + a->m[3] * b->m[2];
    r.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[3];
    r.m[3] = a->m[2] * b->m[1] + a->m[3] * b->m[3];
    *out = r;

    return out;
}
