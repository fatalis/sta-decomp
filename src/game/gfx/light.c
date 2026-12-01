#include "m2c.h"
#include "game/gfx.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"

extern LightState light_bss_0030A2D0;
extern sceVu0FMATRIX light_bss_0030A290;
extern Vec matrix_from_data_001F2150;

f32 Light_CalcIntensity(Vec *origin, Light *l);

void Light_OffsetAll(f32 *arg0) {
    s32 j;
    s32 i;

    for (j = 0; j < 2; j++) {
        if (light_bss_0030A2D0.count[j] != 0) {
            for (i = 0; i < 64; i++) {
                if (light_bss_0030A2D0.lights[j][i].used) {
                    sceVu0AddVector(light_bss_0030A2D0.lights[j][i].pos,
                            light_bss_0030A2D0.lights[j][i].pos, arg0);
                }
            }
        }
    }
}

void Fog_SetReg(Vec *params, Vec *color) {
    Qword q;
    Qword *p;

    q.q = 0;
    p = (Qword *)GsPkt_Alloc(2);
    q.w[0] = 0x10000001;
    q.w[3] = 0x6C010059;
    p[0].q = q.q;
    p[1].q = *(u128 *)params;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x3D, (u64)color->x | (u64)color->y << 8 | (u64)color->z << 16);
    GsPkt_EndAD();
}

void Fog_ApplyDefault(void) {
    Vec c;
    Qword q;
    Qword *p;
    u64 r;
    u64 g;
    u64 b;

    q.q = 0;
    p = (Qword *)GsPkt_Alloc(1);
    q.w[0] = 0x30000001;
    q.w[1] = (u32)&light_bss_0030A2D0.fog[sfx_all_sbss_00201F2C];
    q.w[3] = 0x6C010059;
    p->q = q.q;
    GsPkt_Commit();
    sceVu0CopyVector(&c, &light_bss_0030A2D0.fog[sfx_all_sbss_00201F2C].color);
    GsPkt_BeginAD();
    r = (u64)(255.0f * c.x);
    g = (u64)(255.0f * c.y);
    r |= g << 8;
    b = (u64)(255.0f * c.z);
    GsPkt_SetReg(0x3D, (b << 16) | r);
    GsPkt_EndAD();
}

void Light_UpdateModel(void *a0, s32 mask) {
    Vec *h;
    Vec *h2;
    s32 i;
    s32 j;
    f32 sum;
    f32 inv;
    Vec d;
    Vec c;

    h = &light_bss_0030A2D0.fog[sfx_all_sbss_00201F2C].params;
    h2 = &light_bss_0030A2D0.fog[sfx_all_sbss_00201F2C].color;
    sceVu0CopyVector(light_bss_0030A2D0.accum.color, &zero_vec_003139A0);
    sceVu0CopyVector(light_bss_0030A2D0.accum.range, &zero_vec_003139A0);
    sceVu0CopyMatrix(light_bss_0030A290, a0);
    sum = Light_CalcIntensity((Vec *)light_bss_0030A2D0.accum.pos, &light_bss_0030A2D0.ambient);
    for (i = 0; i < 2; i++) {
        if ((mask & (1 << i)) && light_bss_0030A2D0.count[i]) {
            for (j = 0; j < 64; j++) {
                if (light_bss_0030A2D0.lights[i][j].used) {
                    sum += Light_CalcIntensity(
                            (Vec *)light_bss_0030A2D0.accum.pos, &light_bss_0030A2D0.lights[i][j]);
                }
            }
        }
    }
    inv = 1.0f / sum;
    d.x = light_bss_0030A2D0.accum.color[0] * inv;
    d.y = light_bss_0030A2D0.accum.color[1] * inv;
    d.z = light_bss_0030A2D0.accum.color[2] * inv;
    d.w = 0.0f;
    c.x = light_bss_0030A2D0.accum.range[0] * inv;
    c.y = light_bss_0030A2D0.accum.range[1] * inv;
    c.z = light_bss_0030A2D0.accum.range[2] * inv;
    c.w = light_bss_0030A2D0.accum.range[3] * inv;
    sceVu0InterVector(
            light_bss_0030A2D0.current.color, light_bss_0030A2D0.current.color, &d, 0.85f);
    sceVu0InterVector(
            light_bss_0030A2D0.current.range, light_bss_0030A2D0.current.range, &c, 0.85f);
    if (h && light_bss_0030A2D0.current.range) {
        h->x = light_bss_0030A2D0.current.range[0];
        h->y = light_bss_0030A2D0.current.range[1];
        h->z = 0.5f * (0.999999f - light_bss_0030A2D0.current.range[2]);
        h->w = 0.5f * (1.0f - light_bss_0030A2D0.current.range[3]);
    }
    sceVu0CopyVector(h2, light_bss_0030A2D0.current.color);
    if (!(h2->x <= 1.0f)) {
        h2->x = 1.0f;
    }
    if (h2->x < 0.0f) {
        h2->x = 0.0f;
    }
    if (!(h2->y <= 1.0f)) {
        h2->y = 1.0f;
    }
    if (h2->y < 0.0f) {
        h2->y = 0.0f;
    }
    if (!(h2->z <= 1.0f)) {
        h2->z = 1.0f;
    }
    if (h2->z < 0.0f) {
        h2->z = 0.0f;
    }
}

void Light_CopyColor(Vec *dst, Vec *range) {
    if ((dst == NULL) || (range == NULL)) {
        return;
    }
    dst->x = range->x;
    dst->y = range->y;
    dst->z = 0.5f * (0.999999f - range->z);
    dst->w = 0.5f * (1.0f - range->w);
}

f32 Light_CalcIntensity(Vec *origin, Light *l) {
    Vec v60;
    Vec v50;
    Vec v40;
    Vec v30;
    f32 r = 0.01f * l->intensity;
    f32 k = l->color[3];
    f32 d;
    f32 s;

    sceVu0CopyVector(&v60, l->pos);
    v60.w = 1.0f;
    sceVu0ApplyMatrix(&v60, light_bss_0030A290, &v60);
    sceVu0Normalize(&v50, &v60);
    d = sceVu0InnerProduct(&v50, &matrix_from_data_001F2150);
    d += k;
    if (d < 0.0f) {
        return 0.0f;
    }
    r *= d / (1.0f + k);
    s = sqrtf(sceVu0InnerProduct(&v60, &v60));
    if (l->pos[3] < s) {
        return 0.0f;
    }
    r *= powf(1.0f - s / l->pos[3], l->exponent);
    sceVu0ScaleVector(&v40, l->color, r);
    sceVu0AddVector(light_bss_0030A2D0.accum.color, &v40, light_bss_0030A2D0.accum.color);
    sceVu0ScaleVector(&v30, l->range, r);
    sceVu0AddVector(light_bss_0030A2D0.accum.range, &v30, light_bss_0030A2D0.accum.range);
    return r;
}

void LightGroup_Clear(s32 i) {
    memset(light_bss_0030A2D0.lights[i], 0, sizeof(light_bss_0030A2D0.lights[i]));
    light_bss_0030A2D0.next[i] = 0;
    light_bss_0030A2D0.count[i] = 0;
}

Light *LightGroup_Get(s32 i) {
    if (i < 0) {
        if (i == -1) {
            return &light_bss_0030A2D0.current;
        }
        return &light_bss_0030A2D0.ambient;
    }
    return &light_bss_0030A2D0.lights[i / 64][i % 64];
}

static inline Light *getEnt(s32 id) {
    if (id < 0) {
        if (id == -1) {
            return &light_bss_0030A2D0.current;
        }
        return &light_bss_0030A2D0.ambient;
    }
    return &light_bss_0030A2D0.lights[id / 64][id % 64];
}

s32 Light_Add(s32 idx, Vec *a, Vec *b, Vec *c, f32 f0, f32 f1, f32 f2, f32 f3) {
    s32 i;
    s32 id;
    Light *e;

    i = light_bss_0030A2D0.next[idx];
    for (;;) {
        if (!light_bss_0030A2D0.lights[idx][i].used) {
            light_bss_0030A2D0.next[idx] = i + 1;
            id = i + idx * 64;
            break;
        }
        i++;
        if (i == 64) {
            i = 0;
        }
    }
    e = getEnt(id);
    sceVu0CopyVector(e->pos, a);
    sceVu0ScaleVector(e->color, b, 1.0f / 255.0f);
    e->pos[3] = f0;
    e->color[3] = f1;
    sceVu0CopyVector(e->range, c);
    e->intensity = f2;
    e->exponent = f3;
    e->used = 1;
    light_bss_0030A2D0.count[idx]++;
    return id;
}

void Light_SetAmbient(Vec *a, Vec *b, f32 f) {
    sceVu0CopyVector(light_bss_0030A2D0.ambient.pos, &zero_vec_003139A0);
    light_bss_0030A2D0.ambient.pos[3] = 30000.0f;
    if (b != NULL) {
        sceVu0ScaleVector(light_bss_0030A2D0.ambient.color, b, 1.0f / 255.0f);
    } else {
        sceVu0CopyVector(light_bss_0030A2D0.ambient.color, &zero_vec_003139A0);
        light_bss_0030A2D0.ambient.color[0] = 0.0f;
    }
    light_bss_0030A2D0.ambient.color[3] = 100.0f;
    if (a != NULL) {
        sceVu0CopyVector(light_bss_0030A2D0.ambient.range, a);
    } else {
        light_bss_0030A2D0.ambient.range[2] = 0.0f;
        light_bss_0030A2D0.ambient.range[0] = 1000.0f;
        light_bss_0030A2D0.ambient.range[1] = 15000.0f;
        light_bss_0030A2D0.ambient.range[3] = 1.0f;
    }
    if (f < 0.0f) {
        light_bss_0030A2D0.ambient.intensity = 1.0f;
    } else {
        light_bss_0030A2D0.ambient.intensity = f;
    }
    light_bss_0030A2D0.ambient.exponent = 0.1f;
    light_bss_0030A2D0.ambient.used = 1;
}

void Light_Init(void) {
    memset(&light_bss_0030A2D0, 0, sizeof(light_bss_0030A2D0));
    sceVu0CopyVector(light_bss_0030A2D0.ambient.pos, &zero_vec_003139A0);
    light_bss_0030A2D0.ambient.pos[3] = 30000.0f;
    sceVu0CopyVector(light_bss_0030A2D0.ambient.color, &zero_vec_003139A0);
    light_bss_0030A2D0.ambient.color[0] = 0.0f;
    light_bss_0030A2D0.ambient.color[3] = 100.0f;
    light_bss_0030A2D0.ambient.range[0] = 1000.0f;
    light_bss_0030A2D0.ambient.range[2] = 0.0f;
    light_bss_0030A2D0.ambient.range[1] = 15000.0f;
    light_bss_0030A2D0.ambient.range[3] = 1.0f;
    light_bss_0030A2D0.ambient.intensity = 1.0f;
    light_bss_0030A2D0.ambient.exponent = 0.1f;
    light_bss_0030A2D0.ambient.used = 1;
    light_bss_0030A2D0.accum = light_bss_0030A2D0.ambient;
    light_bss_0030A2D0.current = light_bss_0030A2D0.ambient;
}

/* .bss */
LightState light_bss_0030A2D0;
sceVu0FMATRIX light_bss_0030A290;
