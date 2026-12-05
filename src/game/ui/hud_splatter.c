#include "actor.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "game/texture.h"
#include "game/player.h"

static inline ActorCtl *Hud_GetPlayerCtl(void) {
    if (player_actor == 0) {
        return 0;
    }

    if (player_actor->body == 0) {
        return 0;
    }

    return (ActorCtl *)&player_actor->body->ctl;
}

void Hud_DrawSplatter(void) {
    ActorCtl *ctl;
    u32 color;
    s32 i;
    HudSplat *splat;
    f32 fade;
    u8 alpha;
    Texture *texture;
    f32 top;
    s16 half_w;
    s16 half_h;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 dx;
    s32 dy;
    f32 opacity;

    ctl = Hud_GetPlayerCtl();
    if (ctl == 0) {
        return;
    }

    if (!Game_IsSplatterEnabled()) {
        return;
    }

    for (i = 0, splat = hud_splats; i < 2; i++, splat++) {
        if (splat->delay != 0) {
            continue;
        }

        if (splat->life <= 0) {
            continue;
        }

        fade = splat->life / 55.0f;
        fade = fade * (fade * fade);
        if (splat->life < 0x38) {
            opacity = u2f(splat->rgba[3]);
            alpha = opacity * fade;
        } else {
            alpha = splat->rgba[3];
        }

        color = (u32)alpha << 24 | splat->rgba[2] << 16 | splat->rgba[1] << 8 | splat->rgba[0];
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        if (i == 0 && splat->life > 0x39) {
            Hud_DrawQuad(-0x140, (s32)(-224.0f + hud_letterbox), 0x140,
                    (s32)(224.0f - hud_letterbox),
                    ((3 - (60 - splat->life)) * 16 / 3) << 24 | splat->rgba[2] << 16 |
                            splat->rgba[1] << 8 | splat->rgba[0],
                    1, 0);
        }

        texture = ctl->tex[splat->tex];
        half_w = (s32)(0.5f * ((1 << texture->tex0.TW) * splat->scale_x));
        half_h = (s32)(0.5f * ((1 << texture->tex0.TH) * splat->scale_y));
        dx = splat->flip_x * half_w;
        x0 = (s16)(s32)(splat->x - dx);
        dy = splat->flip_y * half_h;
        y0 = (s16)(s32)(splat->y - dy);
        x1 = (s16)(s32)(splat->x + dx);
        top = -224.0f + hud_letterbox;
        y1 = (s16)(s32)(splat->y + dy);
        if (y0 < top) {
            y0 = (s16)(s32)top;
        }

        if (!(y0 <= 224.0f - hud_letterbox)) {
            y0 = (s16)(s32)(224.0f - hud_letterbox);
        }

        if (y1 < top) {
            y1 = (s16)(s32)top;
        }

        if (!(y1 <= 224.0f - hud_letterbox)) {
            y1 = (s16)(s32)(224.0f - hud_letterbox);
        }

        Hud_DrawQuad(x0, y0, x1, y1, color, 1, texture);
    }
}

void Hud_UpdateSplatter(void) {
    s32 i;
    HudSplat *splat = hud_splats;

    for (i = 0; i < 2; i++, splat++) {
        if (splat->delay > 0) {
            splat->delay--;
        } else if (splat->life > 0) {
            if (splat->life < splat->drift_start) {
                splat->y += (f32)splat->life / (f32)splat->drift_start;
            }

            splat->life--;
        }
    }
}

static void Hud_StartSplatter(u8 *col) {
    s32 i;
    HudSplat *splat;

    for (i = 0, splat = hud_splats; i < 2; i++, splat++) {
        splat->life = 60;
        splat->delay = i * 2;
        splat->drift_start = 55 - (1 - i) * 2;
        splat->x = rand() % 100 - 50;
        splat->y = rand() % 60 - 30;
        splat->scale_x = splat->scale_y = 1.5f + (u16)Rand_Next() * RAND16_UNIT;
        splat->flip_x = rand() % 2 ? 1 : -1;
        splat->flip_y = rand() % 2 ? 1 : -1;
        splat->tex = i;
        splat->rgba[0] = col[0];
        splat->rgba[1] = col[1];
        splat->rgba[2] = col[2];
        splat->rgba[3] = col[3];
    }
}

s32 hud_splatter_colors[12] = { -0x7fffdfc0, -0x7fffcdce, -0x7fffbfce, -0x7fffd800, -0x7fcdf000,
    -0x7fd5fff0, -0x80000000, -0x7fbfbfc0, -0x80000000 };

void Hud_AddSplatter(Vec *pos, s32 kind) {
    ActorCtl *ctl;
    f32 y;
    f32 ang;
    Vec rel;

    ctl = Player_GetCtlInline();
    if (ctl == 0) {
        return;
    }

    if (ctl->in_water) {
        return;
    }

    if (!Game_IsSplatterEnabled()) {
        return;
    }

    if (kind < 0 || kind == 6 || kind == 8) {
        return;
    }

    sceVu0SubVector(&rel, pos, &ctl->body->pos);
    if (!(sqrtf(sceVu0InnerProduct(&rel, &rel)) <= 400.0f)) {
        return;
    }

    sceVu0SubVector(&rel, pos, &ctl->body->pos);
    ang = atan2f(-rel.x, -rel.z) - WRAP(ctl->body->rot.y);
    if (fabsf(WRAP(ang)) <= 0.69813174f) {
        y = rel.y;
        rel.y = 0.0f;
        ang = atan2f(-y, sqrtf(sceVu0InnerProduct(&rel, &rel))) - ctl->body->rot.x;
        if (fabsf(WRAP(ang)) <= 0.69813174f) {
            Hud_StartSplatter((u8 *)&hud_splatter_colors[kind]);
        }
    }
}

HudSplat hud_splats[2];

void Hud_DrawQuad(s32 x0, s32 y0, s32 x1, s32 y1, u32 col, s32 blend, Texture *tex) {
    SpriteRect rect;

    memset(&rect, 0, sizeof(rect));
    rect.color = col;
    rect.gouraud = 1;
    rect.textured = 0;
    rect.blend = blend;
    rect.x0 = ((s16)x0 + 0x800) << 4;
    rect.y0 = ((s16)y0 + 0x800) << 4;
    rect.z0 = -1;
    rect.x1 = ((s16)x1 + 0x800) << 4;
    rect.y1 = ((s16)y1 + 0x800) << 4;
    rect.z1 = -1;
    rect.u0 = 0;
    rect.v0 = 0;
    if (tex) {
        rect.u1 = 1 << tex->tex0.TW << 4;
        rect.v1 = 1 << tex->tex0.TH << 4;
        rect.textured = 1;
        Tex_Bind(tex);
    }

    Draw_Sprite(&rect);
}
