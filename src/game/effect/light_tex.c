#include "sdk/string.h"
#include "game/effect.h"
#include "common.h"
#include "game/math.h"
#include "game/gfx.h"
#include "sdk/math.h"

Vec light_tex_normals[0x100];

static void LightTex_InitNormals(void);

void LightTex_InitAll(void) {
    s32 j, i;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 64; i++) {
            LightTex_InitPacket(&light_tex_cache.textures[j][i]);
        }
    }

    LightTex_InitNormals();
}

static inline void LightTex_BuildInline(
        LightTex *tex, u32 **out, Vec *dirs, Vec *colors, Vec *color) {
    Vec texel;
    Vec view_dirs[4];
    Vec light_colors[4];
    Vec normal;
    Vec *normals;
    Vec *dir_w;
    u16 i;
    u8 light;
    f32 sum;
    f32 ndotl;
    f32 wrap;
    f32 highlight;

    normals = light_tex_normals;
    for (light = 0; light < 4; light++) {
        view_dirs[light].x = frame_view.m[0].x * dirs[light].x + frame_view.m[1].x * dirs[light].y +
                             frame_view.m[2].x * dirs[light].z;
        view_dirs[light].y = frame_view.m[0].y * dirs[light].x + frame_view.m[1].y * dirs[light].y +
                             frame_view.m[2].y * dirs[light].z;
        view_dirs[light].z = frame_view.m[0].z * dirs[light].x + frame_view.m[1].z * dirs[light].y +
                             frame_view.m[2].z * dirs[light].z;
        view_dirs[light].w = dirs[light].w;
        sceVu0CopyVector(&light_colors[light], &colors[light]);
        light_colors[light].w =
                light_colors[light].z + (light_colors[light].x + light_colors[light].y);
        if (light_colors[light].w != 0.0f) {
            light_colors[light].w = 1.0f;
        }
    }

    dir_w = dirs;
    for (i = 0; i < 256; i++) {
        sceVu0CopyVector(&normal, normals++);
        sceVu0CopyVector(&texel, &vec_zero);
        for (light = 0; light < 2; light++) {
            sum = 0.0f;
            ndotl = sceVu0InnerProduct(&view_dirs[light], &normal);
            wrap = 0.5f * (1.0f + ndotl);
            texel.w = 0.0f;
            if (!(ndotl <= 0.0f)) {
                highlight = 0.5f * (ndotl * (tex->params[2] * ndotl) - tex->params[0]);
                if (highlight < 0.0f) {
                    highlight = 0.0f;
                }

                sum += highlight;
                texel.w = highlight * (4.0f * (tex->params[3] * light_colors[light].w));
            }

            if (!(wrap <= 0.0f)) {
                sum += 0.125f * (tex->params[1] * wrap);
            }

            if (!(sum <= 0.0f)) {
                sum = sum * (1.0f + dir_w[light].w);
                texel.x += sum * (color->x * light_colors[light].x);
                texel.y += sum * (color->y * light_colors[light].y);
                texel.z += sum * (color->z * light_colors[light].z);
            }

            texel.x += texel.w * light_colors[light].x;
            texel.y += texel.w * light_colors[light].y;
            texel.z += texel.w * light_colors[light].z;
        }

        if (!(texel.x <= 255.0f)) {
            texel.x = 255.0f;
        }

        if (!(texel.y <= 255.0f)) {
            texel.y = 255.0f;
        }

        if (!(texel.z <= 255.0f)) {
            texel.z = 255.0f;
        }

        *(*out)++ = (u32)texel.z << 16 | ((u32)texel.x | (u32)texel.y << 8) | 0x80000000;
    }
}

void LightTex_Build(LightTex *tex, u32 *out, Vec *dirs, Vec *colors, Vec *color) {
    LightTex_BuildInline(tex, &out, dirs, colors, color);
}

static void LightTex_InitNormals(void) {
    s16 i;
    Vec *out;
    s16 j;
    f32 x;
    f32 z;
    f32 y;
    f32 zz;
    f32 rest;
    f32 xx;
    f32 nx;
    f32 len;
    f32 s;

    out = light_tex_normals;
    for (i = 0; i < 16; i++) {
        x = 2.0f * ((f32)i / 16.0f) - 1.0f;
        xx = x * x;
        for (j = 0; j < 16; j++) {
            z = 2.0f * ((f32)j / 16.0f) - 1.0f;
            zz = z * z;
            rest = 1.0f - zz - xx;
            if (!(rest <= 0.0f)) {
                y = sqrtf(rest);
                nx = x;
            } else {
                len = sqrtf(zz + xx);
                z = z / len;
                nx = x / len;
                y = 0.0f;
            }

            s = 2.0f * y;
            out->x = -(s * z);
            out->y = -(s * nx);
            out->z = -(s * y - 1.0f);
            out->w = 0.0f;
            out++;
        }
    }
}

/* The number of words of the first block that go into the key. It is an
 * unsigned count (a sizeof): that is what makes CodeWarrior unroll this loop
 * by eight with a remainder loop, where the signed `i < 4` below is unrolled
 * completely. */
#define KEY_WORDS (sizeof(MdlLights) / sizeof(u32))

/* Rotate the hash left by a byte and fold a word in. */
static inline u32 mix(u32 hash, u32 word) {
    hash = (hash >> 24) | (hash << 8);
    hash ^= word;

    return hash;
}

u32 LightTex_HashKey(u32 hash, MdlLights *lights, Vec *tail_in) {
    u32 *block = (u32 *)lights;
    u32 *tail = (u32 *)tail_in;
    s32 i;

    for (i = 0; i < KEY_WORDS; i++) {
        hash = mix(hash, *block);
        block += 1; /* with block++ the unrolled loop bumps it every two words */
    }

    for (i = 0; i < 4; i++) {
        hash = mix(hash, tail[i]);
    }

    return hash;
}

void LightTex_InitPacket(LightTex *tex) {
    memset(tex, 0, sizeof(LightTex));
    tex->unk_0 = 0;
    tex->id = 0;
    tex->dma_tag[0] = 0x6000004B;
    tex->dma_tag[3] = 0x5100004B;
    tex->upload_tag.lo = 5;
    tex->upload_tag.hi = 0x10000000;
    tex->upload_tag.regs = 0xE;
    tex->texflush.reg = 0x3F;
    tex->bitbltbuf.reg = 0x50;
    tex->trxpos.reg = 0x51;
    tex->trxreg.reg = 0x52;
    tex->trxdir.reg = 0x53;
    tex->image_tag.lo = 0x40;
    tex->image_tag.hi = 0x08000000;
    tex->image_tag.regs = 0;
    tex->bind_tag.lo = 0x8003;
    tex->bind_tag.hi = 0x10000000;
    tex->bind_tag.regs = 0xE;
    tex->bind_texflush.reg = 0x3F;
    tex->tex0.reg = 7;
    tex->tex1.reg = 0x15;
    memset(tex->texels, 0xFF, sizeof(tex->texels));
    tex->texflush.data = -1;
    tex->bitbltbuf.data = 0;
    tex->trxpos.data = 0;
    tex->trxreg.data = 0x0000001000000010ULL;
    tex->trxdir.data = 0;
    tex->tex0.data = 0;
    tex->tex1.data = 0x60;
    tex->bind_texflush.data = -1;
}
