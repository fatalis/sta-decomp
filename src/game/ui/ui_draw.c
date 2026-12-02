#include "game/gfx.h"
#include "game/texture.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "sdk/math.h"
#include "game/ui.h"

Qword ui_sprite_queue[17 * 9];
s32 ui_sprite_count;

/* Needs mwcps2-3.0b38 (config/game_cflags.txt). */
void Ui_FlushSprites(void) {
    Qword q;
    Qword *out;
    u32 i;

    if (ui_sprite_count > 0) {
        if (ui_sprite_tex != 0) {
            Tex_BindFlush(ui_sprite_tex);
        }
        out = (Qword *)(s32)GsPkt_Alloc(ui_sprite_count * 9 + 3);
        q.q = 0;
        q.w[0] = (ui_sprite_count * 9 + 2) | 0x10000000;
        q.w[3] = ((ui_sprite_count * 9 + 1) << 16) | 0x6C00C000;
        out[0] = q;
        if (ui_sprite_tex != 0) {
            q.q = 0;
            q.d[0] = (u64)ui_sprite_count | (0x8000 | ((u64)0x90AE4000 << 32));
            q.d[1] = 0x3434343E | ((u64)4 << 32);
            out[1] = q;
            out += 2;
        } else {
            q.q = 0;
            q.d[0] = (u64)ui_sprite_count | (0x8000 | ((u64)0x90A64000 << 32));
            q.d[1] = 0x3434343E | ((u64)4 << 32);
            out[1] = q;
            out += 2;
        }
        ui_sprite_tex = (Texture *)-1;
        for (i = 0; i < ui_sprite_count * 9; i++) {
            *out++ = ui_sprite_queue[i];
        }
        q.q = 0;
        q.w[2] = vu1_prim_addr | 0x15000000;
        q.w[3] = 0x11000000;
        *out = q;
        GsPkt_CloseChain();
        ui_sprite_count = 0;
    }
}

static inline void Ui_Rotate(Vec2 *p, const f32 *m) {
    Vec2 t;

    t.x = p->x * m[0] + p->y * m[1];
    t.y = p->x * m[2] + p->y * m[3];
    *p = t;
}

void Ui_DrawSprite(Texture *tex, const f32 *rect, const f32 *uv, const UiColor *color,
        const Mtx2 *m, s32 mode) {
    Vec2 p0, p1, p2, p3;
    Qword q;
    Qword *out;

    if (color->b[3] < 2) {
        return;
    }
    switch (mode) {
    default:
        p0.x = rect[0];
        p0.y = rect[1];
        p1.x = rect[0];
        p1.y = rect[3];
        p2.x = rect[2];
        p2.y = rect[1];
        p3.x = rect[2];
        p3.y = rect[3];
        break;
    case 1:
        p0.x = rect[2];
        p0.y = rect[1];
        p1.x = rect[2];
        p1.y = rect[3];
        p2.x = rect[0];
        p2.y = rect[1];
        p3.x = rect[0];
        p3.y = rect[3];
        break;
    case 2:
        p0.x = rect[0];
        p0.y = rect[3];
        p1.x = rect[0];
        p1.y = rect[1];
        p2.x = rect[2];
        p2.y = rect[3];
        p3.x = rect[2];
        p3.y = rect[1];
        break;
    case 3:
        p0.x = rect[2];
        p0.y = rect[3];
        p1.x = rect[2];
        p1.y = rect[1];
        p2.x = rect[0];
        p2.y = rect[3];
        p3.x = rect[0];
        p3.y = rect[1];
        break;
    }
    Ui_Rotate(&p0, m->m);
    Ui_Rotate(&p1, m->m);
    Ui_Rotate(&p2, m->m);
    Ui_Rotate(&p3, m->m);
    p0.x += m->x;
    p0.y += m->y;
    p1.x += m->x;
    p1.y += m->y;
    p2.x += m->x;
    p2.y += m->y;
    p3.x += m->x;
    p3.y += m->y;
    if (ui_sprite_tex != tex || ui_sprite_count >= 16) {
        Ui_FlushSprites();
        ui_sprite_tex = tex;
    }
    out = &ui_sprite_queue[ui_sprite_count * 9];
    q.w[0] = (((color->b[3] * ui_alpha) / 128) << 24) | (color->b[2] << 16) | (color->b[1] << 8) |
             color->b[0];
    q.w[1] = 0;
    q.w[2] = 1;
    q.w[3] = 0;
    out[0] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[1] = q;
    q.w[0] = (u32)(16.0f * p0.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p0.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    out[2] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * (uv[1] + uv[3])) - 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[3] = q;
    q.w[0] = (u32)(16.0f * p1.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p1.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    out[4] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) - 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[5] = q;
    q.w[0] = (u32)(16.0f * p2.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p2.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    out[6] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) - 8;
    q.w[1] = (u32)(16.0f * (uv[3] + uv[1])) - 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[7] = q;
    q.w[0] = (u32)(16.0f * p3.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p3.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    out[8] = q;
    ui_sprite_count++;
}

void Ui_SetAlphaClamped(s32 alpha) {
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 0x80) {
        alpha = 0x80;
    }
    ui_alpha = alpha;
}

void Ui_DrawSpriteRotated(
        Texture *tex, const f32 *rect, const f32 *uv, const UiColor *color, f32 angle, s32 unused) {
    f32 cx, cy, half_w, half_h, sin_a, cos_a;
    Qword *out;
    Qword q;

    if (color->b[3] < 2) {
        return;
    }
    if (ui_sprite_tex != tex || ui_sprite_count >= 16) {
        Ui_FlushSprites();
        ui_sprite_tex = tex;
    }
    out = &ui_sprite_queue[ui_sprite_count * 9];
    half_w = 0.5f * (rect[2] - rect[0]);
    half_h = 0.5f * (rect[3] - rect[1]);
    cx = rect[0] + half_w;
    cy = rect[1] + half_h;
    sin_a = sinf(angle);
    cos_a = cosf(angle);
    q.w[0] = color->b[0] |
             ((color->b[1] << 8) | ((color->b[2] << 16) | ((color->b[3] * ui_alpha / 128) << 24)));
    q.w[1] = 0;
    q.w[2] = 1;
    q.w[3] = 0;
    out[0] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[1] = q;
    q.w[0] = (u32)(16.0f * (cx + (cos_a * -half_w - sin_a * -half_h))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (sin_a * -half_w + cos_a * -half_h))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    out[2] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * (uv[1] + uv[3])) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[3] = q;
    q.w[0] = (u32)(16.0f * (cx + (cos_a * -half_w - sin_a * half_h))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (sin_a * -half_w + cos_a * half_h))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    out[4] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) + 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[5] = q;
    q.w[0] = (u32)(16.0f * (cx + (cos_a * half_w - sin_a * -half_h))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (sin_a * half_w + cos_a * -half_h))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    out[6] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) + 8;
    q.w[1] = (u32)(16.0f * (uv[3] + uv[1])) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    out[7] = q;
    q.w[0] = (u32)(16.0f * (cx + (cos_a * half_w - sin_a * half_h))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (sin_a * half_w + cos_a * half_h))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    out[8] = q;
    ui_sprite_count++;
}

Texture *ui_sprite_tex = (Texture *)-1;
s32 ui_alpha = 0x80;
