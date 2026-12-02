#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"

void Mtx_LerpNormalize(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4], f32 t) {
    sceVu0InterVector(out[0], a[0], b[0], t);
    sceVu0InterVector(out[1], a[1], b[1], t);
    sceVu0InterVector(out[2], a[2], b[2], t);
    sceVu0Normalize(out[0], out[0]);
    sceVu0Normalize(out[1], out[1]);
    sceVu0Normalize(out[2], out[2]);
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

void Mtx_Lerp(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4], f32 t) {
    sceVu0InterVector(out[0], a[0], b[0], t);
    sceVu0InterVector(out[1], a[1], b[1], t);
    sceVu0InterVector(out[2], a[2], b[2], t);
    sceVu0InterVector(out[3], a[3], b[3], t);
    out[3][3] = 1.0f;
}

void Mtx_AxisAngle(f32 *m, Vec *axis, f32 angle) {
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
    m[0] = c + t * xx;
    m[4] = t * xy - zs;
    m[8] = ys + t * zx;
    m[1] = zs + t * xy;
    m[5] = c + t * yy;
    m[9] = t * yz - xs;
    m[2] = t * zx - ys;
    m[6] = xs + t * yz;
    m[10] = c + t * zz;
    m[14] = 0.0f;
    m[13] = 0.0f;
    m[12] = 0.0f;
    m[11] = 0.0f;
    m[7] = 0.0f;
    m[3] = 0.0f;
    m[15] = 1.0f;
}
