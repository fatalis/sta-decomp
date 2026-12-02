#include "actor.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"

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
        splat->scale_x = splat->scale_y = 1.5f + (u16)Rand_Next() * 1.5259022e-05f;
        splat->flip_x = rand() % 2 ? 1 : -1;
        splat->flip_y = rand() % 2 ? 1 : -1;
        splat->tex = i;
        splat->rgba[0] = col[0];
        splat->rgba[1] = col[1];
        splat->rgba[2] = col[2];
        splat->rgba[3] = col[3];
    }
}

s32 hud_splatter_colors[0xc] = { -0x7fffdfc0, -0x7fffcdce, -0x7fffbfce, -0x7fffd800, -0x7fcdf000,
    -0x7fd5fff0, -0x80000000, -0x7fbfbfc0, -0x80000000 };

void Hud_AddSplatter(f32 *pos, s32 kind) {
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
            Hud_StartSplatter(&hud_splatter_colors[kind]);
        }
    }
}

HudSplat hud_splats[2];
