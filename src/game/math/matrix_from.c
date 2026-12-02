#include "game/math.h"
#include "sdk/math.h"
#include "game/libvu0.h"

void Mtx_FromTransform(Mtx *out, Mtx *in) {
    f32 flip[4][4];
    f32 pos[4];

    sceVu0CopyVector(pos, &in->m[3]);
    Mtx_AxisAngle((f32 *)flip, &in->m[1], PI);
    sceVu0MulMatrix(out, flip, in);
    sceVu0CopyVector(&out->m[3], pos);
}

void Mtx_LookDir(Mtx *m, f32 x, f32 y, f32 z) {
    Vec side;
    Vec up;
    Vec dir;

    if (x == 0.0f && y == 0.0f && z == 0.0f) {
        sceVu0CopyMatrix(m, &mtx_identity);

        return;
    }

    dir.x = x;
    dir.y = y;
    dir.z = z;
    *(s32 *)&dir.w = 0;
    sceVu0Normalize(&dir, &dir);
    if (0.9999f < fabsf(dir.y)) {
        sceVu0CopyVector(&side, &axis_x);
    } else {
        sceVu0OuterProduct(&side, &axis_y, &dir);
    }

    sceVu0Normalize(&side, &side);
    sceVu0OuterProduct(&up, &dir, &side);
    sceVu0CopyVector(&m->m[0], &side);
    sceVu0CopyVector(&m->m[1], &up);
    sceVu0CopyVector(&m->m[2], &dir);
    sceVu0CopyVector(&m->m[3], &vec_origin);
}

void Mtx_RotateToward(Mtx *m, f32 x, f32 z) {
    /* volatile: retail keeps this local on the stack and reloads it at each use. */
    volatile f32 diff_copy;
    Vec target;
    Vec dir;
    f32 ref_yaw;
    f32 yaw;
    f32 diff;
    f32 angle;

    target.x = x;
    target.w = 1.0f;
    target.z = z;
    target.y = 0.0f;
    sceVu0SubVector(&dir, &target, &vec_origin);
    sceVu0Normalize(&dir, &dir);
    ref_yaw = atan2f(axis_z.x, axis_z.z);
    asinf(axis_z.y);
    yaw = atan2f(dir.x, dir.z);
    asinf(dir.y);
    diff = yaw - ref_yaw;
    diff = diff - TWO_PI * (s32)(diff / TWO_PI);
    if (diff > PI) {
        diff -= TWO_PI;
    } else if (diff < -PI) {
        diff += TWO_PI;
    }

    diff_copy = diff;
    angle = PI + diff;
    sceVu0RotMatrixY(m, &mtx_identity,
            (angle - TWO_PI * (s32)(INV_TWO_PI * angle)) + (angle < 0.0f ? TWO_PI : 0.0f) - PI);
}
