#include "common.h"
#include "game/math.h"

void Noise_InitWrap(void) {
    Noise_Init();
}

void Noise_Eval(Noise *noise, u32 count, f32 *out, f32 x, f32 lo, f32 hi) {
    f32 fade_in;
    f32 fade_out;
    f32 scale;
    f32 roughness;
    f32 base;
    f32 fade;
    f32 amp;
    f32 pos;
    f32 t;
    u8 *idx;
    u32 i;

    fade_in = noise->fade_in;
    fade_out = noise->fade_out;
    scale = noise->scale;
    roughness = noise->roughness;
    base = noise->base;
    amp = noise->amp;
    fade = 1.0f;
    idx = noise->idx;
    if (x < lo) {
        x = lo;
    }
    if (!(x <= hi)) {
        x = hi;
    }
    if (noise->fade_ends != 0) {
        if (x < lo + fade_in) {
            t = (x - lo) / fade_in;
            fade *= (3.0f - 2.0f * t) * (t * t);
        }
        if (!(x <= hi - fade_out)) {
            t = (hi - x) / fade_out;
            fade *= (3.0f - 2.0f * t) * (t * t);
        }
    }
    pos = x * scale;
    if (noise->fbm != 0) {
        for (i = 0; i < count; i++) {
            f32 r = Noise_Fbm(pos + (f32)noise_perm[idx[i]], 1.0f - roughness, 2.0f, 6.0f);

            out[i] = amp * (r * fade) + base * fade;
        }
    } else {
        for (i = 0; i < count; i++) {
            f32 v = 4096.0f + (pos + (f32)noise_perm[idx[i]]);
            s32 k = (s32)v;
            u8 a = k;
            f32 f = v - (f32)k;
            f32 g0 = f * noise_grad1[noise_perm[a]];
            f32 d = (f - 1.0f) * noise_grad1[noise_perm[(u8)(a + 1)]] - g0;
            f32 s = (3.0f - 2.0f * f) * (f * f);
            f32 r = g0 + s * d;

            out[i] = amp * (r * fade) + base * fade;
        }
    }
}
