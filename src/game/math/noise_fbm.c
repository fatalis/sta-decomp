#include "sdk/math.h"
#include "game/math.h"
#include "sdk/stdlib.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
s32 noise_fbm_bss_00316A20[0x204];
f32 noise_fbm_bss_00315200[0x202][3];
f32 noise_fbm_bss_003141F0[0x1010 / sizeof(f32[2])][2];
f32 noise_fbm_bss_003139E0[0x204];
f32 noise_fbm_weights[0xc];

f32 Noise_Fbm(f32 x, f32 p, f32 lac, f32 oct) {
    f32 freq;
    s32 i;
    f32 *w;
    f32 sum;
    s32 j;
    f32 *q;

    if (noise_fbm_sdata_00201C94 != 0 || p != noise_fbm_sdata_00201C8C) {
        noise_fbm_sdata_00201C90 = 0.0f;
        freq = 1.0f;
        noise_fbm_sdata_00201C8C = p;
        for (i = 0; i <= oct; i++) {
            noise_fbm_weights[i] = powf(freq, -p);
            noise_fbm_sdata_00201C90 += noise_fbm_weights[i];
            freq *= lac;
        }
        noise_fbm_sdata_00201C94 = 0;
        noise_fbm_sdata_00201C90 = 1.0f / powf(noise_fbm_sdata_00201C90, 0.83f);
    }
    sum = 0.0f;
    for (i = 0; i < oct; i++) {
        f32 wt = noise_fbm_weights[i];
        f32 v = 4096.0f + x;
        s32 k = (s32)v;
        u8 a = k;
        f32 f = v - (f32)k;
        f32 g0 = f * noise_fbm_bss_003139E0[noise_fbm_bss_00316A20[a]];
        f32 d = (f - 1.0f) * noise_fbm_bss_003139E0[noise_fbm_bss_00316A20[(u8)(a + 1)]] - g0;
        f32 s = (3.0f - 2.0f * f) * (f * f);
        f32 r = g0 + s * d;

        sum += wt * r;
        x *= lac;
    }
    sum *= noise_fbm_sdata_00201C90;
    return sum;
}

void Noise_Init(void) {
    s32 i, j, k;
    f32 s;

    srand(0);
    for (i = 0; i < 256; i++) {
        noise_fbm_bss_00316A20[i] = i;
        noise_fbm_bss_003139E0[i] = (f32)((rand() % 512) - 256) / 256.0f;
        for (j = 0; j < 2; j++) {
            noise_fbm_bss_003141F0[i][j] = (f32)((rand() % 512) - 256) / 256.0f;
        }
        s = 1.0f / sqrtf(noise_fbm_bss_003141F0[i][0] * noise_fbm_bss_003141F0[i][0] +
                           noise_fbm_bss_003141F0[i][1] * noise_fbm_bss_003141F0[i][1]);
        noise_fbm_bss_003141F0[i][0] = noise_fbm_bss_003141F0[i][0] * s;
        noise_fbm_bss_003141F0[i][1] = noise_fbm_bss_003141F0[i][1] * s;
        for (j = 0; j < 3; j++) {
            noise_fbm_bss_00315200[i][j] = (f32)((rand() % 512) - 256) / 256.0f;
        }
        s = 1.0f / sqrtf(noise_fbm_bss_00315200[i][0] * noise_fbm_bss_00315200[i][0] +
                           noise_fbm_bss_00315200[i][1] * noise_fbm_bss_00315200[i][1] +
                           noise_fbm_bss_00315200[i][2] * noise_fbm_bss_00315200[i][2]);
        noise_fbm_bss_00315200[i][0] = noise_fbm_bss_00315200[i][0] * s;
        noise_fbm_bss_00315200[i][1] = noise_fbm_bss_00315200[i][1] * s;
        noise_fbm_bss_00315200[i][2] = noise_fbm_bss_00315200[i][2] * s;
    }
    while (--i) {
        k = noise_fbm_bss_00316A20[i];
        noise_fbm_bss_00316A20[i] = noise_fbm_bss_00316A20[j = rand() % 256];
        noise_fbm_bss_00316A20[j] = k;
    }
    for (i = 0; i < 258; i++) {
        noise_fbm_bss_00316A20[256 + i] = noise_fbm_bss_00316A20[i];
        noise_fbm_bss_003139E0[256 + i] = noise_fbm_bss_003139E0[i];
        for (j = 0; j < 2; j++) {
            noise_fbm_bss_003141F0[256 + i][1 - j] = noise_fbm_bss_003141F0[i][1 - j];
        }
        for (j = 0; j < 3; j++) {
            noise_fbm_bss_00315200[256 + i][2 - j] = noise_fbm_bss_00315200[i][2 - j];
        }
    }
}

f32 noise_fbm_sdata_00201C8C = -1000.0f;
f32 noise_fbm_sdata_00201C90 = 1.0f;
s32 noise_fbm_sdata_00201C94 = 1;
