#include "game/math.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"

LightState light_state;
sceVu0FMATRIX light_view;

static f32 Light_CalcIntensity(Vec *origin, Light *light);

void Light_OffsetAll(f32 *offset) {
    s32 j;
    s32 i;

    for (j = 0; j < 2; j++) {
        if (light_state.count[j] != 0) {
            for (i = 0; i < 64; i++) {
                if (light_state.lights[j][i].used) {
                    sceVu0AddVector(
                            light_state.lights[j][i].pos, light_state.lights[j][i].pos, offset);
                }
            }
        }
    }
}

void Fog_SetReg(Vec *params, Vec *color) {
    Qword tag;
    Qword *dst;

    tag.q = 0;
    dst = (Qword *)GsPkt_Alloc(2);
    tag.w[0] = 0x10000001;
    tag.w[3] = 0x6C010059;
    dst[0].q = tag.q;
    dst[1].q = *(u128 *)params;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x3D, (u64)color->x | (u64)color->y << 8 | (u64)color->z << 16);
    GsPkt_EndAD();
}

void Fog_ApplyDefault(void) {
    Vec color;
    Qword tag;
    Qword *dst;
    u64 r;
    u64 g;
    u64 b;

    tag.q = 0;
    dst = (Qword *)GsPkt_Alloc(1);
    tag.w[0] = 0x30000001;
    tag.w[1] = (u32)&light_state.fog[gs_dbuff_index];
    tag.w[3] = 0x6C010059;
    dst->q = tag.q;
    GsPkt_Commit();
    sceVu0CopyVector(&color, &light_state.fog[gs_dbuff_index].color);
    GsPkt_BeginAD();
    r = (u64)(255.0f * color.x);
    g = (u64)(255.0f * color.y);
    r |= g << 8;
    b = (u64)(255.0f * color.z);
    GsPkt_SetReg(0x3D, (b << 16) | r);
    GsPkt_EndAD();
}

void Light_UpdateFog(void *view, s32 mask) {
    Vec *params;
    Vec *color;
    s32 i;
    s32 j;
    f32 total;
    f32 inv;
    Vec avg_color;
    Vec avg_range;

    params = &light_state.fog[gs_dbuff_index].params;
    color = &light_state.fog[gs_dbuff_index].color;
    sceVu0CopyVector(light_state.accum.color, &vec_zero);
    sceVu0CopyVector(light_state.accum.range, &vec_zero);
    sceVu0CopyMatrix(light_view, view);
    total = Light_CalcIntensity((Vec *)light_state.accum.pos, &light_state.ambient);
    for (i = 0; i < 2; i++) {
        if ((mask & (1 << i)) && light_state.count[i]) {
            for (j = 0; j < 64; j++) {
                if (light_state.lights[i][j].used) {
                    total += Light_CalcIntensity(
                            (Vec *)light_state.accum.pos, &light_state.lights[i][j]);
                }
            }
        }
    }
    inv = 1.0f / total;
    avg_color.x = light_state.accum.color[0] * inv;
    avg_color.y = light_state.accum.color[1] * inv;
    avg_color.z = light_state.accum.color[2] * inv;
    avg_color.w = 0.0f;
    avg_range.x = light_state.accum.range[0] * inv;
    avg_range.y = light_state.accum.range[1] * inv;
    avg_range.z = light_state.accum.range[2] * inv;
    avg_range.w = light_state.accum.range[3] * inv;
    sceVu0InterVector(light_state.current.color, light_state.current.color, &avg_color, 0.85f);
    sceVu0InterVector(light_state.current.range, light_state.current.range, &avg_range, 0.85f);
    if (params && light_state.current.range) {
        params->x = light_state.current.range[0];
        params->y = light_state.current.range[1];
        params->z = 0.5f * (0.999999f - light_state.current.range[2]);
        params->w = 0.5f * (1.0f - light_state.current.range[3]);
    }
    sceVu0CopyVector(color, light_state.current.color);
    if (!(color->x <= 1.0f)) {
        color->x = 1.0f;
    }
    if (color->x < 0.0f) {
        color->x = 0.0f;
    }
    if (!(color->y <= 1.0f)) {
        color->y = 1.0f;
    }
    if (color->y < 0.0f) {
        color->y = 0.0f;
    }
    if (!(color->z <= 1.0f)) {
        color->z = 1.0f;
    }
    if (color->z < 0.0f) {
        color->z = 0.0f;
    }
}

void Fog_RangeToParams(Vec *dst, Vec *range) {
    if ((dst == NULL) || (range == NULL)) {
        return;
    }
    dst->x = range->x;
    dst->y = range->y;
    dst->z = 0.5f * (0.999999f - range->z);
    dst->w = 0.5f * (1.0f - range->w);
}

static f32 Light_CalcIntensity(Vec *origin, Light *light) {
    Vec rel;
    Vec dir;
    Vec color_add;
    Vec range_add;
    f32 weight = 0.01f * light->intensity;
    f32 facing = light->color[3];
    f32 facing_dot;
    f32 dist;

    sceVu0CopyVector(&rel, light->pos);
    rel.w = 1.0f;
    sceVu0ApplyMatrix(&rel, light_view, &rel);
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
    sceVu0ScaleVector(&color_add, light->color, weight);
    sceVu0AddVector(light_state.accum.color, &color_add, light_state.accum.color);
    sceVu0ScaleVector(&range_add, light->range, weight);
    sceVu0AddVector(light_state.accum.range, &range_add, light_state.accum.range);
    return weight;
}

void LightGroup_Clear(s32 group) {
    memset(light_state.lights[group], 0, sizeof(light_state.lights[group]));
    light_state.next[group] = 0;
    light_state.count[group] = 0;
}

Light *LightGroup_Get(s32 id) {
    if (id < 0) {
        if (id == -1) {
            return &light_state.current;
        }
        return &light_state.ambient;
    }
    return &light_state.lights[id / 64][id % 64];
}

static inline Light *Light_GetInline(s32 id) {
    if (id < 0) {
        if (id == -1) {
            return &light_state.current;
        }
        return &light_state.ambient;
    }
    return &light_state.lights[id / 64][id % 64];
}

s32 Light_Add(s32 group, Vec *pos, Vec *color, Vec *range, f32 reach, f32 facing, f32 intensity,
        f32 exponent) {
    s32 i;
    s32 id;
    Light *light;

    i = light_state.next[group];
    for (;;) {
        if (!light_state.lights[group][i].used) {
            light_state.next[group] = i + 1;
            id = i + group * 64;
            break;
        }
        i++;
        if (i == 64) {
            i = 0;
        }
    }
    light = Light_GetInline(id);
    sceVu0CopyVector(light->pos, pos);
    sceVu0ScaleVector(light->color, color, 1.0f / 255.0f);
    light->pos[3] = reach;
    light->color[3] = facing;
    sceVu0CopyVector(light->range, range);
    light->intensity = intensity;
    light->exponent = exponent;
    light->used = 1;
    light_state.count[group]++;
    return id;
}

void Light_SetAmbient(Vec *range, Vec *color, f32 intensity) {
    sceVu0CopyVector(light_state.ambient.pos, &vec_zero);
    light_state.ambient.pos[3] = 30000.0f;
    if (color != NULL) {
        sceVu0ScaleVector(light_state.ambient.color, color, 1.0f / 255.0f);
    } else {
        sceVu0CopyVector(light_state.ambient.color, &vec_zero);
        light_state.ambient.color[0] = 0.0f;
    }
    light_state.ambient.color[3] = 100.0f;
    if (range != NULL) {
        sceVu0CopyVector(light_state.ambient.range, range);
    } else {
        light_state.ambient.range[2] = 0.0f;
        light_state.ambient.range[0] = 1000.0f;
        light_state.ambient.range[1] = 15000.0f;
        light_state.ambient.range[3] = 1.0f;
    }
    if (intensity < 0.0f) {
        light_state.ambient.intensity = 1.0f;
    } else {
        light_state.ambient.intensity = intensity;
    }
    light_state.ambient.exponent = 0.1f;
    light_state.ambient.used = 1;
}

void Light_Init(void) {
    memset(&light_state, 0, sizeof(light_state));
    sceVu0CopyVector(light_state.ambient.pos, &vec_zero);
    light_state.ambient.pos[3] = 30000.0f;
    sceVu0CopyVector(light_state.ambient.color, &vec_zero);
    light_state.ambient.color[0] = 0.0f;
    light_state.ambient.color[3] = 100.0f;
    light_state.ambient.range[0] = 1000.0f;
    light_state.ambient.range[2] = 0.0f;
    light_state.ambient.range[1] = 15000.0f;
    light_state.ambient.range[3] = 1.0f;
    light_state.ambient.intensity = 1.0f;
    light_state.ambient.exponent = 0.1f;
    light_state.ambient.used = 1;
    light_state.accum = light_state.ambient;
    light_state.current = light_state.ambient;
}
