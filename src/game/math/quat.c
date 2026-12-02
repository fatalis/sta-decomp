#include "game/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"

void Quat_ToMatrix(Mtx *out, Vec *q) {
    Mtx m;
    f32 w;
    f32 x;
    Vec v;
    f32 y;
    f32 z;

    sceVu0CopyVector(&v, q);
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    m.m[0].x = 1.0f - 2.0f * (y * y + z * z);
    m.m[0].y = 2.0f * (x * y + z * w);
    m.m[0].z = 2.0f * (x * z - y * w);
    m.m[1].x = 2.0f * (x * y - z * w);
    m.m[1].y = 1.0f - 2.0f * (x * x + z * z);
    m.m[1].z = 2.0f * (y * z + x * w);
    m.m[2].x = 2.0f * (x * z + y * w);
    m.m[2].y = 2.0f * (y * z - x * w);
    m.m[2].z = 1.0f - 2.0f * (x * x + y * y);
    m.m[0].w = 0.0f;
    m.m[1].w = 0.0f;
    m.m[2].w = 0.0f;
    m.m[3].w = 1.0f;
    m.m[3].x = 0.0f;
    m.m[3].y = 0.0f;
    m.m[3].z = 0.0f;
    sceVu0CopyMatrix(out, &m);
}

static inline f32 hs(f32 *d, f32 x) {
    *d = sqrtf(x) / 2.0f;

    return 1.0f / (4.0f * *d);
}

void Mtx_ToQuat(Vec *out, Mtx *mtx) {
    f32 m[4][4];
    f32 q[4];
    f32 trace;
    f32 f;
    s32 i;
    s32 j;
    s32 k;

    sceVu0Normalize((Vec *)m[0], &mtx->m[0]);
    sceVu0Normalize((Vec *)m[1], &mtx->m[1]);
    sceVu0Normalize((Vec *)m[2], &mtx->m[2]);
    sceVu0CopyVector((Vec *)m[3], &vec_zero);
    m[3][3] = 1.0f;
    trace = m[0][0] + m[1][1] + m[2][2] + 1.0f;
    if (!(trace < 1.0f)) {
        f = hs(&q[3], trace);
        q[0] = f * (m[1][2] - m[2][1]);
        q[1] = f * (m[2][0] - m[0][2]);
        q[2] = f * (m[0][1] - m[1][0]);
    } else {
        if (m[0][0] < m[1][1]) {
            if (m[1][1] < m[2][2]) {
                i = 2;
            } else {
                i = 1;
            }
        } else {
            if (m[0][0] < m[2][2]) {
                i = 2;
            } else {
                i = 0;
            }
        }

        j = (i + 1) % 3;
        k = (j + 1) % 3;
        f = hs(&q[i], m[i][i] - m[j][j] - m[k][k] + 1.0f);
        q[j] = f * (m[i][j] + m[j][i]);
        q[k] = f * (m[i][k] + m[k][i]);
        q[3] = f * (m[j][k] - m[k][j]);
    }

    sceVu0CopyVector(out, (Vec *)q);
}

void Quat_FromAxisAngle(Vec *q, Vec *axis, f32 angle) {
    f32 s;
    f32 half;

    half = 0.5f * angle;
    s = sinf(half);
    q->x = axis->x * s;
    q->y = axis->y * s;
    q->z = axis->z * s;
    q->w = cosf(half);
}

void Quat_ToMatrixB(f32 *m, Vec *q) {
    f32 s, n;
    f32 xs, ys, zs;
    f32 wx, wy, wz, xx, xy, xz, yy, yz, zz;
    f32 x, y, z, w;

    x = q->x;
    y = q->y;
    z = q->z;
    w = q->w;
    n = x * x + y * y + z * z + w * w;
    s = n > 1e-5f ? 2.0f / n : 0.0f;
    xs = x * s;
    ys = y * s;
    zs = z * s;
    wx = w * xs;
    xx = x * xs;
    wy = w * ys;
    wz = w * zs;
    xy = x * ys;
    xz = x * zs;
    zz = z * zs;
    yy = y * ys;
    yz = y * zs;
    m[0] = 1.0f - (yy + zz);
    m[4] = xy - wz;
    m[8] = xz + wy;
    m[1] = xy + wz;
    m[5] = 1.0f - (xx + zz);
    m[9] = yz - wx;
    m[2] = xz - wy;
    m[6] = yz + wx;
    m[10] = 1.0f - (xx + yy);
    m[14] = 0.0f;
    m[13] = 0.0f;
    m[12] = 0.0f;
    m[11] = 0.0f;
    m[7] = 0.0f;
    m[3] = 0.0f;
    m[15] = 1.0f;
}

Vec vec_zero;
