#include "game/math.h"
#include "sdk/math.h"

Mtx2 *Mtx2_Rotate(Mtx2 *o, f32 x) {
    Mtx2 t;
    f32 s = sinf(x);
    f32 c = cosf(x);

    t.m[0] = c;
    t.m[1] = -s;
    t.m[2] = s;
    t.m[3] = c;
    *o = t;
    return o;
}

Mtx2 *Mtx2_Mul(Mtx2 *o, Mtx2 *a, Mtx2 *b) {
    Mtx2 t;

    t.m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[2];
    t.m[2] = a->m[2] * b->m[0] + a->m[3] * b->m[2];
    t.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[3];
    t.m[3] = a->m[2] * b->m[1] + a->m[3] * b->m[3];
    *o = t;
    return o;
}
