#include "game/math.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/gfx.h"

PointLightState point_light_state;
sceVu0FMATRIX point_light_view;

f32 PointLight_CalcIntensity(PointLight *light) {
    Vec rel;
    Vec dir;
    f32 weight = 0.01f * light->intensity;
    f32 facing = light->facing;
    f32 facing_dot;
    f32 dist;

    sceVu0CopyVector(&rel, light->pos);
    rel.w = 1.0f;
    sceVu0ApplyMatrix(&rel, point_light_view, &rel);
    sceVu0Normalize(&dir, &rel);
    facing_dot = sceVu0InnerProduct(&dir, &axis_z);
    facing_dot += facing;
    if (facing_dot < 0.0f) {
        return 0.0f;
    }
    weight *= facing_dot / (1.0f + facing);
    dist = sqrtf(sceVu0InnerProduct(&rel, &rel));
    if (light->pos[3] < dist) {
        return 0.0f;
    }
    weight *= powf(1.0f - dist / light->pos[3], light->exponent);
    point_light_state.sum[0] += light->alpha * weight;
    point_light_state.sum[1] += light->r * weight;
    point_light_state.sum[2] += light->g * weight;
    point_light_state.sum[3] += light->b * weight;
    point_light_state.sum[4] += light->radius * weight;
    point_light_state.sum[5] += light->angle_step * weight;
    return weight;
}

void PointLight_Update(void *view) {
    s32 i;
    s32 j;
    s32 count;
    f32 total;
    f32 inv;

    count = 0;
    total = 0.0f;
    point_light_state.sum[0] = 0.0f;
    point_light_state.sum[1] = 0.0f;
    point_light_state.sum[2] = 0.0f;
    point_light_state.sum[3] = 0.0f;
    point_light_state.sum[4] = 0.0f;
    point_light_state.sum[5] = 0.0f;
    sceVu0CopyMatrix(point_light_view, view);
    for (i = 0; i < 2; i++) {
        if (point_light_state.count[i]) {
            for (j = 0; j < 32; j++) {
                if (point_light_state.lights[i][j].used) {
                    total += PointLight_CalcIntensity(&point_light_state.lights[i][j]);
                    count++;
                }
            }
        }
    }
    if (count) {
        inv = 1.0f / total;
        point_light_state.blend.alpha = point_light_state.sum[0] * inv;
        point_light_state.blend.r = point_light_state.sum[1] * inv;
        point_light_state.blend.g = point_light_state.sum[2] * inv;
        point_light_state.blend.b = point_light_state.sum[3] * inv;
        point_light_state.blend.radius = point_light_state.sum[4] * inv;
        point_light_state.blend.angle_step = point_light_state.sum[5] * inv;
    } else {
        inv = 1.0f;
        point_light_state.blend.alpha = point_light_state.sum[0] * inv;
        point_light_state.blend.r = point_light_state.sum[1] * inv;
        point_light_state.blend.g = point_light_state.sum[2] * inv;
        point_light_state.blend.b = point_light_state.sum[3] * inv;
        point_light_state.blend.radius = point_light_state.sum[4] * inv;
        point_light_state.blend.angle_step = point_light_state.sum[5] * inv;
    }
    ScreenFx_SetRadialBlur(point_light_state.blend.alpha, point_light_state.blend.r,
            point_light_state.blend.g, point_light_state.blend.b, point_light_state.blend.radius,
            point_light_state.blend.angle_step);
}

void PointLight_OffsetAll(f32 *offset) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (point_light_state.count[i] != 0) {
            for (j = 0; j < 32; j++) {
                if (point_light_state.lights[i][j].used != 0) {
                    sceVu0AddVector(point_light_state.lights[i][j].pos,
                            point_light_state.lights[i][j].pos, offset);
                }
            }
        }
    }
}

void PointLightGroup_Clear(s32 group) {
    memset(point_light_state.lights[group], 0, sizeof(point_light_state.lights[group]));
    point_light_state.count[group] = 0;
}

s32 PointLight_Add(s32 group, Vec *pos, f32 reach, f32 facing, f32 intensity, f32 exponent,
        u8 alpha, u8 r, u8 g, u8 b, u16 radius, u8 angle_step) {
    s32 i;
    s32 id;
    PointLight *light;

    for (i = 0; i < 32; i++) {
        if (point_light_state.lights[group & 1][i].used == 0) {
            id = i + (group & 1) * 32;
            goto found;
        }
    }
    id = -1;
found:
    if (id == -1) {
        return id;
    }
    light = &point_light_state.lights[(u32)id >> 5][id & 31];
    sceVu0CopyVector(light->pos, pos);
    light->pos[3] = reach;
    light->intensity = intensity;
    light->exponent = exponent;
    light->facing = facing;
    light->used = 1;
    light->alpha = alpha;
    light->r = r;
    light->g = g;
    light->b = b;
    light->radius = radius;
    light->angle_step = angle_step;
    point_light_state.count[group]++;
    return id;
}

void PointLight_Init(void) {
    memset(&point_light_state, 0, sizeof(point_light_state));
    sceVu0CopyVector(point_light_state.base.pos, &vec_zero);
    point_light_state.base.pos[3] = 40000.0f;
    point_light_state.base.facing = 100.0f;
    point_light_state.base.intensity = 1.0f;
    point_light_state.base.exponent = 0.1f;
    point_light_state.base.used = 1;
    point_light_state.base.alpha = 0x18;
    point_light_state.base.r = 8;
    point_light_state.base.g = 8;
    point_light_state.base.b = 8;
    point_light_state.base.radius = 0x40;
    point_light_state.base.angle_step = 0x78;
    point_light_state.unk_20 = point_light_state.base;
    point_light_state.blend = point_light_state.base;
}
