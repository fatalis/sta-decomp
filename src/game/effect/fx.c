#include "game/texture.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "sdk/math.h"
#include "game/core.h"

static inline f32 Fx_RandomOffset(void) {
    return (1.0f / 65535.0f) * (f32)(u32)(Rand_Next() & 0xFFFF) - 0.5f;
}

void Fx_RandomInSphere(Vec *out, f32 radius, f32 exponent) {
    f32 x, y, z;
    f32 len_sq;
    f32 scale;
    f32 radius_sq = radius * radius;
    f32 diameter = 2.0f * radius;

    do {
        x = diameter * Fx_RandomOffset();
        y = diameter * Fx_RandomOffset();
        z = diameter * Fx_RandomOffset();
        len_sq = x * x + y * y + z * z;
    } while (len_sq > radius_sq + 0.01f);

    if (exponent != 1.0f && !(radius <= 0.01f)) {
        scale = powf(sqrtf(len_sq) / radius, exponent);
        x *= scale;
        y *= scale;
        z *= scale;
    }

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 0.0f;
}

LightTexCache light_tex_cache;
Texture *light_tex_vram;
s32 light_tex_calls;
s32 light_tex_tbp;
LightTex *light_tex_bound;

FxParticle *Fx_GetParent(FxParticle *part) {
    u16 idx;

    idx = part->parent;
    if (idx == 0xFFFF) {
        return NULL;
    }

    return &fx_particles[idx];
}

static inline FxParticle *Fx_ParticleInline(u16 id) {
    if (id == 0xFFFF) {
        return 0;
    }

    return &fx_particles[id];
}

void Fx_GetWorldMatrix(FxParticle *part, Mtx *out) {
    Vec axis;
    Mtx spin;
    Mtx parent_mtx;
    FxParticle *parent;

    sceVu0CopyMatrix(out, &part->m);
    sceVu0CopyVector(&out->m[3], &part->pos);
    out->m[3].w = 1.0f;
    if (part->angle != 0.0f) {
        sceVu0CopyVector(&axis, part->spin);
        axis.w = 0.0f;
        Mtx_AxisAngle((f32 *)&spin, &axis, part->angle);
        sceVu0MulMatrix(out, out, &spin);
    }

    if (part->local) {
        parent = Fx_ParticleInline(part->parent);
        if (parent != 0) {
            Fx_GetWorldMatrix(parent, &parent_mtx);
        } else {
            sceVu0CopyMatrix(&parent_mtx, &part->inst->m);
        }

        sceVu0MulMatrix(out, &parent_mtx, out);
    }
}

static inline FxParticle *Fx_ParentInline(FxParticle *part) {
    u16 idx = part->parent;

    if (idx == 0xFFFF) {
        return 0;
    }

    return &fx_particles[idx];
}

static inline void Fx_WorldVelInline(FxParticle *part, Vec *out) {
    FxParticle *parent;
    Vec parent_vel;
    Mtx parent_mtx;

    parent = Fx_GetParent(part);
    if (part->local && parent) {
        Fx_GetWorldMatrix(parent, &parent_mtx);
        Fx_GetWorldVel(parent, &parent_vel);
        sceVu0ApplyMatrix(out, &parent_mtx, &part->vel);
        sceVu0AddVector(out, out, &parent_vel);
    } else {
        sceVu0CopyVector(out, &part->vel);
    }
}

void Fx_GetWorldVel(FxParticle *part, Vec *out) {
    FxParticle *parent3;
    FxParticle *parent;
    FxParticle *parent2;
    Vec parent_vel;
    Mtx parent_mtx;
    Vec parent2_vel;
    Mtx parent2_mtx;
    Vec parent3_vel;
    Mtx parent3_mtx;

    parent = Fx_ParentInline(part);
    if (part->local && parent) {
        Fx_GetWorldMatrix(parent, &parent_mtx);
        parent2 = Fx_ParentInline(parent);
        if (parent->local && parent2) {
            Fx_GetWorldMatrix(parent2, &parent2_mtx);
            parent3 = Fx_ParentInline(parent2);
            if (parent2->local && parent3) {
                Fx_GetWorldMatrix(parent3, &parent3_mtx);
                Fx_WorldVelInline(parent3, &parent3_vel);
                sceVu0ApplyMatrix(&parent2_vel, &parent3_mtx, &parent2->vel);
                sceVu0AddVector(&parent2_vel, &parent2_vel, &parent3_vel);
            } else {
                sceVu0CopyVector(&parent2_vel, &parent2->vel);
            }

            sceVu0ApplyMatrix(&parent_vel, &parent2_mtx, &parent->vel);
            sceVu0AddVector(&parent_vel, &parent_vel, &parent2_vel);
        } else {
            sceVu0CopyVector(&parent_vel, &parent->vel);
        }

        sceVu0ApplyMatrix(out, &parent_mtx, &part->vel);
        sceVu0AddVector(out, out, &parent_vel);
    } else {
        sceVu0CopyVector(out, &part->vel);
    }
}

static inline LightTex *LightTex_Find(s32 key) {
    u32 i;

    for (i = 0; i < light_tex_cache.count[gs_dbuff_index]; i++) {
        if (light_tex_cache.textures[gs_dbuff_index][i].id == key) {
            return &light_tex_cache.textures[gs_dbuff_index][i];
        }
    }

    return 0;
}

/* LightTex_Bind reaches a new light texture from the start of its 0x4E0-byte row in the
 * cache (they start 0x10 into the cache); &strips[k][n] gives other register use. */
typedef struct {
    u8 pad[0x10];
    u8 s[0x4D0];
} LightTexRow;

s32 LightTex_Bind(u32 params, MdlLights *lights, Vec *color_in) {
    s32 color = (s32)color_in;
    s32 key;
    LightTex *tex;
    LightTexRow *row;
    Qword *pkt;

    key = (s32)LightTex_HashKey(params, lights, color);
    tex = LightTex_Find(key);
    if (tex) {
        if (light_tex_bound != tex) {
            Qword tag;

            pkt = GsPkt_Alloc(1);
            tag.q = 0;
            tag.w[0] = 0x50000000;
            tag.w[1] = (u32)tex->dma_tag;
            *pkt = tag;
            light_tex_calls++;
        }
    } else {
        Qword tag;
        union {
            u32 w;
            u8 b[4];
        } param_bytes;

        param_bytes.w = params;
        row = &((LightTexRow(*)[64]) &
                light_tex_cache)[gs_dbuff_index][light_tex_cache.count[gs_dbuff_index]];
        tex = (LightTex *)row->s;
        ((LightTex *)row->s)->bitbltbuf.data = ((u64)light_tex_tbp << 32) | ((u64)1 << 48);
        ((LightTex *)row->s)->tex0.data = (s64)light_tex_tbp | (0x10004000 | ((u64)5 << 32));
        tex->params[0] = param_bytes.b[0] / 9.0f;
        tex->params[1] = param_bytes.b[1] / 9.0f;
        tex->params[2] = param_bytes.b[2] / 9.0f;
        tex->params[3] = param_bytes.b[3] / 9.0f;
        LightTex_Build(tex, tex->texels, (Vec *)lights->dir, (Vec *)lights->col, (Vec *)color);
        light_tex_cache.count[gs_dbuff_index]++;
        tex->id = key;
        pkt = GsPkt_Alloc(1);
        tag.q = 0;
        tag.w[0] = 0x50000000;
        tag.w[1] = (u32)tex->dma_tag;
        *pkt = tag;
        light_tex_calls++;
    }

    light_tex_bound = tex;

    return 1;
}

void LightTex_ResetBound(void) {
    light_tex_bound = 0;
}

void LightTex_ReleaseVram(void) {
    Tex_Release(light_tex_vram);
    light_tex_vram = NULL;
}

void LightTex_BeginFrame(void) {
    light_tex_cache.count[gs_dbuff_index] = 0;
    light_tex_bound = 0;
    light_tex_calls = 0;
    light_tex_vram = Tex_Resident(4, 0, 0);
    light_tex_tbp = light_tex_vram->vram_base;
}
