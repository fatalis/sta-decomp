#include "actor.h"
#include "game/ui.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/core.h"
#include "sdk/stdlib.h"

void Hud_UpdateHitMarkers(void) {
    s32 i;
    HudMarker *marker = hud_markers;

    for (i = 0; i < 2; i++, marker++) {
        if (marker->delay > 0) {
            marker->delay--;
        } else if (marker->life > 0) {
            if (marker->life < marker->drift_start) {
                marker->y += (f32)marker->life / (f32)marker->drift_start;
            }
            marker->life--;
        }
    }
}

static void Hud_StartHitMarkers(u8 *col) {
    s32 i;
    HudMarker *marker;

    for (i = 0, marker = hud_markers; i < 2; i++, marker++) {
        marker->life = 60;
        marker->delay = i * 2;
        marker->drift_start = 55 - (1 - i) * 2;
        marker->x = rand() % 100 - 50;
        marker->y = rand() % 60 - 30;
        marker->scale_x = marker->scale_y = 1.5f + (u16)Rand_Next() * 1.5259022e-05f;
        marker->flip_x = rand() % 2 ? 1 : -1;
        marker->flip_y = rand() % 2 ? 1 : -1;
        marker->tex = i;
        marker->rgba[0] = col[0];
        marker->rgba[1] = col[1];
        marker->rgba[2] = col[2];
        marker->rgba[3] = col[3];
    }
}

s32 hud_marker_colors[0xc] = { -0x7fffdfc0, -0x7fffcdce, -0x7fffbfce, -0x7fffd800, -0x7fcdf000,
    -0x7fd5fff0, -0x80000000, -0x7fbfbfc0, -0x80000000 };

void Hud_AddHitMarker(f32 *pos, s32 kind) {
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
    if (!Game_GetFlag54b6()) {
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
            Hud_StartHitMarkers(&hud_marker_colors[kind]);
        }
    }
}

HudMarker hud_markers[2];
