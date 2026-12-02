#include "game/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"

void Mtx_LerpNormalize(Mtx *out, Mtx *a, Mtx *b, f32 t) {
    sceVu0InterVector(&out->m[0], &a->m[0], &b->m[0], t);
    sceVu0InterVector(&out->m[1], &a->m[1], &b->m[1], t);
    sceVu0InterVector(&out->m[2], &a->m[2], &b->m[2], t);
    sceVu0Normalize(&out->m[0], &out->m[0]);
    sceVu0Normalize(&out->m[1], &out->m[1]);
    sceVu0Normalize(&out->m[2], &out->m[2]);
}

void Mtx_LerpScaled(Vec *out, Vec *a, Vec *b, f32 t) {
    Vec scale_a, scale_b, scale;

    scale_a.x = sqrtf(sceVu0InnerProduct(&a[0], &a[0]));
    scale_a.y = sqrtf(sceVu0InnerProduct(&a[1], &a[1]));
    scale_a.z = sqrtf(sceVu0InnerProduct(&a[2], &a[2]));
    scale_b.x = sqrtf(sceVu0InnerProduct(&b[0], &b[0]));
    scale_b.y = sqrtf(sceVu0InnerProduct(&b[1], &b[1]));
    scale_b.z = sqrtf(sceVu0InnerProduct(&b[2], &b[2]));
    sceVu0InterVector(&scale, &scale_a, &scale_b, t);
    sceVu0InterVector(&out[0], &a[0], &b[0], t);
    sceVu0InterVector(&out[1], &a[1], &b[1], t);
    sceVu0InterVector(&out[2], &a[2], &b[2], t);
    sceVu0Normalize(&out[0], &out[0]);
    sceVu0Normalize(&out[1], &out[1]);
    sceVu0Normalize(&out[2], &out[2]);
    sceVu0ScaleVector(&out[0], &out[0], scale.x);
    sceVu0ScaleVector(&out[1], &out[1], scale.y);
    sceVu0ScaleVector(&out[2], &out[2], scale.z);
}

void Mtx_LerpNormalizeB(Mtx *out, Mtx *a, Mtx *b, f32 t) {
    sceVu0InterVector(&out->m[0], &a->m[0], &b->m[0], t);
    sceVu0InterVector(&out->m[1], &a->m[1], &b->m[1], t);
    sceVu0InterVector(&out->m[2], &a->m[2], &b->m[2], t);
    sceVu0InterVector(&out->m[3], &a->m[3], &b->m[3], t);
    sceVu0Normalize(&out->m[0], &out->m[0]);
    sceVu0Normalize(&out->m[1], &out->m[1]);
    sceVu0Normalize(&out->m[2], &out->m[2]);
    out->m[3].w = 1.0f;
}

void Mtx_LerpScaledB(Vec *out, Vec *a, Vec *b, f32 t) {
    Vec scale_a, scale_b, scale;

    scale_a.x = sqrtf(sceVu0InnerProduct(&a[0], &a[0]));
    scale_a.y = sqrtf(sceVu0InnerProduct(&a[1], &a[1]));
    scale_a.z = sqrtf(sceVu0InnerProduct(&a[2], &a[2]));
    scale_b.x = sqrtf(sceVu0InnerProduct(&b[0], &b[0]));
    scale_b.y = sqrtf(sceVu0InnerProduct(&b[1], &b[1]));
    scale_b.z = sqrtf(sceVu0InnerProduct(&b[2], &b[2]));
    sceVu0InterVector(&scale, &scale_a, &scale_b, t);
    sceVu0InterVector(&out[0], &a[0], &b[0], t);
    sceVu0InterVector(&out[1], &a[1], &b[1], t);
    sceVu0InterVector(&out[2], &a[2], &b[2], t);
    sceVu0InterVector(&out[3], &a[3], &b[3], t);
    out[3].w = 1.0f;
    sceVu0Normalize(&out[0], &out[0]);
    sceVu0Normalize(&out[1], &out[1]);
    sceVu0Normalize(&out[2], &out[2]);
    sceVu0ScaleVector(&out[0], &out[0], scale.x);
    sceVu0ScaleVector(&out[1], &out[1], scale.y);
    sceVu0ScaleVector(&out[2], &out[2], scale.z);
}

void Mtx_Lerp(Mtx *out, Mtx *a, Mtx *b, f32 t) {
    sceVu0InterVector(&out->m[0], &a->m[0], &b->m[0], t);
    sceVu0InterVector(&out->m[1], &a->m[1], &b->m[1], t);
    sceVu0InterVector(&out->m[2], &a->m[2], &b->m[2], t);
    sceVu0InterVector(&out->m[3], &a->m[3], &b->m[3], t);
    out->m[3].w = 1.0f;
}

void Mtx_AxisAngle(Mtx *m, Vec *axis, f32 angle) {
    Vec v;
    f32 c, s, t;
    f32 xx, yy, zz, xy, yz, zx, xs, ys, zs;
    f32 x, y, z;

    c = cosf(angle);
    s = sinf(angle);
    t = 1.0f - c;
    if (sqrtf(sceVu0InnerProduct(axis, axis)) < 1e-5f) {
        sceVu0CopyMatrix(m, &mtx_identity);

        return;
    }

    sceVu0Normalize(&v, axis);
    x = v.x;
    y = v.y;
    z = v.z;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    xy = x * y;
    yz = y * z;
    zx = z * x;
    xs = x * s;
    ys = y * s;
    zs = z * s;
    m->m[0].x = c + t * xx;
    m->m[1].x = t * xy - zs;
    m->m[2].x = ys + t * zx;
    m->m[0].y = zs + t * xy;
    m->m[1].y = c + t * yy;
    m->m[2].y = t * yz - xs;
    m->m[0].z = t * zx - ys;
    m->m[1].z = xs + t * yz;
    m->m[2].z = c + t * zz;
    m->m[3].z = 0.0f;
    m->m[3].y = 0.0f;
    m->m[3].x = 0.0f;
    m->m[2].w = 0.0f;
    m->m[1].w = 0.0f;
    m->m[0].w = 0.0f;
    m->m[3].w = 1.0f;
}
