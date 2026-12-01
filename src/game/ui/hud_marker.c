#include "m2c.h"
#include "actor.h"
#include "game/ui.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/core.h"
#include "sdk/stdlib.h"

s32 Rand_Next(void);

void Hud_ResetMarkers(void) {
    s32 i;
    HudMarker *e = hud_marker_bss_004B4BE0;

    for (i = 0; i < 2; i++, e++) {
        if (e->delay > 0) {
            e->delay--;
        } else if (e->life > 0) {
            if (e->life < e->drift_start) {
                e->y += (f32)e->life / (f32)e->drift_start;
            }
            e->life--;
        }
    }
}

void Hud_RandomizeMarker(u8 *col) {
    s32 i;
    HudMarker *p;

    for (i = 0, p = hud_marker_bss_004B4BE0; i < 2; i++, p++) {
        p->life = 60;
        p->delay = i * 2;
        p->drift_start = 55 - (1 - i) * 2;
        p->x = rand() % 100 - 50;
        p->y = rand() % 60 - 30;
        p->scale_x = p->scale_y = 1.5f + (u16)Rand_Next() * 1.5259022e-05f;
        p->flip_x = rand() % 2 ? 1 : -1;
        p->flip_y = rand() % 2 ? 1 : -1;
        p->tex = i;
        p->rgba[0] = col[0];
        p->rgba[1] = col[1];
        p->rgba[2] = col[2];
        p->rgba[3] = col[3];
    }
}

s32 D_001F38C0[0xc] = { -0x7fffdfc0, -0x7fffcdce, -0x7fffbfce, -0x7fffd800, -0x7fcdf000,
    -0x7fd5fff0, -0x80000000, -0x7fbfbfc0, -0x80000000 };

void Hud_AddMarker(f32 *a0, s32 a1) {
    ActorCtl *p;
    f32 y;
    f32 t;
    Vec v;

    p = Player_GetCtl();
    if (p == 0) {
        return;
    }
    if (p->unk_3A1.f.b7) {
        return;
    }
    if (!Game_GetFlag54b6()) {
        return;
    }
    if (a1 < 0 || a1 == 6 || a1 == 8) {
        return;
    }
    sceVu0SubVector(&v, a0, ((s8 *)p->body));
    if (!(sqrtf(sceVu0InnerProduct(&v, &v)) <= 400.0f)) {
        return;
    }
    sceVu0SubVector(&v, a0, ((s8 *)p->body));
    t = atan2f(-v.x, -v.z) - WRAP(*(f32 *)(((s8 *)p->body) + 0x24));
    if (fabsf(WRAP(t)) <= 0.69813174f) {
        y = v.y;
        v.y = 0.0f;
        t = atan2f(-y, sqrtf(sceVu0InnerProduct(&v, &v))) - *(f32 *)(((s8 *)p->body) + 0x20);
        if (fabsf(WRAP(t)) <= 0.69813174f) {
            Hud_RandomizeMarker(&D_001F38C0[a1]);
        }
    }
}

/* .bss */
HudMarker hud_marker_bss_004B4BE0[2];
