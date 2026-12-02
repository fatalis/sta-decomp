#include "sdk/math.h"
#include "game/math.h"
#include "sdk/stdlib.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
s32 noise_perm[0x204];
f32 noise_grad3[0x202][3];
f32 noise_grad2[0x1010 / sizeof(f32[2])][2];
f32 noise_grad1[0x204];
f32 noise_fbm_weights[0xc];

f32 Noise_Fbm(f32 x, f32 h, f32 lacunarity, f32 octaves) {
    f32 freq;
    s32 i;
    f32 *w;
    f32 sum;
    s32 j;
    f32 *q;

    if (noise_fbm_first != 0 || h != noise_fbm_h) {
        noise_fbm_norm = 0.0f;
        freq = 1.0f;
        noise_fbm_h = h;
        for (i = 0; i <= octaves; i++) {
            noise_fbm_weights[i] = powf(freq, -h);
            noise_fbm_norm += noise_fbm_weights[i];
            freq *= lacunarity;
        }
        noise_fbm_first = 0;
        noise_fbm_norm = 1.0f / powf(noise_fbm_norm, 0.83f);
    }
    sum = 0.0f;
    for (i = 0; i < octaves; i++) {
        f32 weight = noise_fbm_weights[i];
        f32 v = 4096.0f + x;
        s32 k = (s32)v;
        u8 a = k;
        f32 f = v - (f32)k;
        f32 g0 = f * noise_grad1[noise_perm[a]];
        f32 d = (f - 1.0f) * noise_grad1[noise_perm[(u8)(a + 1)]] - g0;
        f32 s = (3.0f - 2.0f * f) * (f * f);
        f32 r = g0 + s * d;

        sum += weight * r;
        x *= lacunarity;
    }
    sum *= noise_fbm_norm;
    return sum;
}

void Noise_Init(void) {
    s32 i, j, swap;
    f32 inv_len;

    srand(0);
    for (i = 0; i < 256; i++) {
        noise_perm[i] = i;
        noise_grad1[i] = (f32)((rand() % 512) - 256) / 256.0f;
        for (j = 0; j < 2; j++) {
            noise_grad2[i][j] = (f32)((rand() % 512) - 256) / 256.0f;
        }
        inv_len = 1.0f / sqrtf(noise_grad2[i][0] * noise_grad2[i][0] +
                                 noise_grad2[i][1] * noise_grad2[i][1]);
        noise_grad2[i][0] = noise_grad2[i][0] * inv_len;
        noise_grad2[i][1] = noise_grad2[i][1] * inv_len;
        for (j = 0; j < 3; j++) {
            noise_grad3[i][j] = (f32)((rand() % 512) - 256) / 256.0f;
        }
        inv_len = 1.0f / sqrtf(noise_grad3[i][0] * noise_grad3[i][0] +
                                 noise_grad3[i][1] * noise_grad3[i][1] +
                                 noise_grad3[i][2] * noise_grad3[i][2]);
        noise_grad3[i][0] = noise_grad3[i][0] * inv_len;
        noise_grad3[i][1] = noise_grad3[i][1] * inv_len;
        noise_grad3[i][2] = noise_grad3[i][2] * inv_len;
    }
    while (--i) {
        swap = noise_perm[i];
        noise_perm[i] = noise_perm[j = rand() % 256];
        noise_perm[j] = swap;
    }
    for (i = 0; i < 258; i++) {
        noise_perm[256 + i] = noise_perm[i];
        noise_grad1[256 + i] = noise_grad1[i];
        for (j = 0; j < 2; j++) {
            noise_grad2[256 + i][1 - j] = noise_grad2[i][1 - j];
        }
        for (j = 0; j < 3; j++) {
            noise_grad3[256 + i][2 - j] = noise_grad3[i][2 - j];
        }
    }
}

f32 noise_fbm_h = -1000.0f;
f32 noise_fbm_norm = 1.0f;
s32 noise_fbm_first = 1;
