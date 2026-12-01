#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/gfx.h"

extern sceVu0FMATRIX point_light_bss_0030C3E0;
extern Vec matrix_from_data_001F2150;
extern PointLightState point_light_bss_0030C420;

f32 PointLight_CalcIntensity(PointLight *e) {
    Vec v;
    Vec n;
    f32 k = 0.01f * e->intensity;
    f32 s = e->unk_18;
    f32 d;
    f32 r;

    sceVu0CopyVector(&v, e->pos);
    v.w = 1.0f;
    sceVu0ApplyMatrix(&v, point_light_bss_0030C3E0, &v);
    sceVu0Normalize(&n, &v);
    d = sceVu0InnerProduct(&n, &matrix_from_data_001F2150);
    d += s;
    if (d < 0.0f) {
        return 0.0f;
    }
    k *= d / (1.0f + s);
    r = sqrtf(sceVu0InnerProduct(&v, &v));
    if (e->pos[3] < r) {
        return 0.0f;
    }
    k *= powf(1.0f - r / e->pos[3], e->exponent);
    point_light_bss_0030C420.sum[0] += e->alpha * k;
    point_light_bss_0030C420.sum[1] += e->r * k;
    point_light_bss_0030C420.sum[2] += e->g * k;
    point_light_bss_0030C420.sum[3] += e->b * k;
    point_light_bss_0030C420.sum[4] += e->radius * k;
    point_light_bss_0030C420.sum[5] += e->angle_step * k;
    return k;
}

void PointLight_Update(void *arg0) {
    s32 i;
    s32 j;
    s32 cnt;
    f32 sum;
    f32 inv;

    cnt = 0;
    sum = 0.0f;
    point_light_bss_0030C420.sum[0] = 0.0f;
    point_light_bss_0030C420.sum[1] = 0.0f;
    point_light_bss_0030C420.sum[2] = 0.0f;
    point_light_bss_0030C420.sum[3] = 0.0f;
    point_light_bss_0030C420.sum[4] = 0.0f;
    point_light_bss_0030C420.sum[5] = 0.0f;
    sceVu0CopyMatrix(point_light_bss_0030C3E0, arg0);
    for (i = 0; i < 2; i++) {
        if (point_light_bss_0030C420.count[i]) {
            for (j = 0; j < 32; j++) {
                if (point_light_bss_0030C420.lights[i][j].used) {
                    sum += PointLight_CalcIntensity(&point_light_bss_0030C420.lights[i][j]);
                    cnt++;
                }
            }
        }
    }
    if (cnt) {
        inv = 1.0f / sum;
        point_light_bss_0030C420.blend.alpha = point_light_bss_0030C420.sum[0] * inv;
        point_light_bss_0030C420.blend.r = point_light_bss_0030C420.sum[1] * inv;
        point_light_bss_0030C420.blend.g = point_light_bss_0030C420.sum[2] * inv;
        point_light_bss_0030C420.blend.b = point_light_bss_0030C420.sum[3] * inv;
        point_light_bss_0030C420.blend.radius = point_light_bss_0030C420.sum[4] * inv;
        point_light_bss_0030C420.blend.angle_step = point_light_bss_0030C420.sum[5] * inv;
    } else {
        inv = 1.0f;
        point_light_bss_0030C420.blend.alpha = point_light_bss_0030C420.sum[0] * inv;
        point_light_bss_0030C420.blend.r = point_light_bss_0030C420.sum[1] * inv;
        point_light_bss_0030C420.blend.g = point_light_bss_0030C420.sum[2] * inv;
        point_light_bss_0030C420.blend.b = point_light_bss_0030C420.sum[3] * inv;
        point_light_bss_0030C420.blend.radius = point_light_bss_0030C420.sum[4] * inv;
        point_light_bss_0030C420.blend.angle_step = point_light_bss_0030C420.sum[5] * inv;
    }
    ScreenFx_SetFlashParams(point_light_bss_0030C420.blend.alpha, point_light_bss_0030C420.blend.r,
            point_light_bss_0030C420.blend.g, point_light_bss_0030C420.blend.b,
            point_light_bss_0030C420.blend.radius, point_light_bss_0030C420.blend.angle_step);
}

void PointLight_OffsetAll(f32 *arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (point_light_bss_0030C420.count[i] != 0) {
            for (j = 0; j < 32; j++) {
                if (point_light_bss_0030C420.lights[i][j].used != 0) {
                    sceVu0AddVector(point_light_bss_0030C420.lights[i][j].pos,
                            point_light_bss_0030C420.lights[i][j].pos, arg0);
                }
            }
        }
    }
}

void PointLightGroup_Clear(s32 i) {
    memset(point_light_bss_0030C420.lights[i], 0, sizeof(point_light_bss_0030C420.lights[i]));
    point_light_bss_0030C420.count[i] = 0;
}

s32 PointLight_Add(
        s32 idx, Vec *v, f32 f0, f32 f1, f32 f2, f32 f3, u8 c0, u8 c1, u8 c2, u8 c3, u16 h, u8 c4) {
    s32 i;
    s32 id;
    PointLight *e;

    for (i = 0; i < 32; i++) {
        if (point_light_bss_0030C420.lights[idx & 1][i].used == 0) {
            id = i + (idx & 1) * 32;
            goto found;
        }
    }
    id = -1;
found:
    if (id == -1) {
        return id;
    }
    e = &point_light_bss_0030C420.lights[(u32)id >> 5][id & 31];
    sceVu0CopyVector(e->pos, v);
    e->pos[3] = f0;
    e->intensity = f2;
    e->exponent = f3;
    e->unk_18 = f1;
    e->used = 1;
    e->alpha = c0;
    e->r = c1;
    e->g = c2;
    e->b = c3;
    e->radius = h;
    e->angle_step = c4;
    point_light_bss_0030C420.count[idx]++;
    return id;
}

void PointLight_Init(void) {
    memset(&point_light_bss_0030C420, 0, sizeof(point_light_bss_0030C420));
    sceVu0CopyVector(point_light_bss_0030C420.base.pos, &zero_vec_003139A0);
    point_light_bss_0030C420.base.pos[3] = 40000.0f;
    point_light_bss_0030C420.base.unk_18 = 100.0f;
    point_light_bss_0030C420.base.intensity = 1.0f;
    point_light_bss_0030C420.base.exponent = 0.1f;
    point_light_bss_0030C420.base.used = 1;
    point_light_bss_0030C420.base.alpha = 0x18;
    point_light_bss_0030C420.base.r = 8;
    point_light_bss_0030C420.base.g = 8;
    point_light_bss_0030C420.base.b = 8;
    point_light_bss_0030C420.base.radius = 0x40;
    point_light_bss_0030C420.base.angle_step = 0x78;
    point_light_bss_0030C420.unk_20 = point_light_bss_0030C420.base;
    point_light_bss_0030C420.blend = point_light_bss_0030C420.base;
}

/* .bss */
PointLightState point_light_bss_0030C420;
sceVu0FMATRIX point_light_bss_0030C3E0;
