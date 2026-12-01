#include "actor.h"
#include "game/ui.h"
#include "game/data.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/texture.h"

static inline ActorCtl *getCompassState(void) {
    if (player_sbss_002022E4 == 0) {
        return 0;
    }
    if (player_sbss_002022E4->body == 0) {
        return 0;
    }
    return (ActorCtl *)&player_sbss_002022E4->body->ctl;
}

void Hud_DrawCompass(void) {
    ActorCtl *state;
    u32 color;
    s32 i;
    HudMarker *marker;
    f32 fade;
    u8 alpha;
    Texture *texture;
    f32 top;
    s16 halfWidth;
    s16 halfHeight;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 xOffset;
    s32 yOffset;
    f32 opacity;

    state = getCompassState();
    if (state == 0) {
        return;
    }
    if (!Game_GetFlag54b6()) {
        return;
    }
    for (i = 0, marker = hud_marker_bss_004B4BE0; i < 2; i++, marker++) {
        if (marker->delay != 0) {
            continue;
        }
        if (marker->life <= 0) {
            continue;
        }
        fade = marker->life / 55.0f;
        fade = fade * (fade * fade);
        if (marker->life < 0x38) {
            opacity = u2f(marker->rgba[3]);
            alpha = opacity * fade;
        } else {
            alpha = marker->rgba[3];
        }
        color = (u32)alpha << 24 | marker->rgba[2] << 16 | marker->rgba[1] << 8 | marker->rgba[0];
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        if (i == 0 && marker->life > 0x39) {
            Hud_DrawQuad(-0x140, (s32)(-224.0f + hud_warning_sbss_002022E0), 0x140,
                    (s32)(224.0f - hud_warning_sbss_002022E0),
                    ((3 - (60 - marker->life)) * 16 / 3) << 24 | marker->rgba[2] << 16 |
                            marker->rgba[1] << 8 | marker->rgba[0],
                    1, 0);
        }
        texture = state->tex[marker->tex];
        halfWidth = (s32)(0.5f * ((1 << texture->tex0.TW) * marker->scale_x));
        halfHeight = (s32)(0.5f * ((1 << texture->tex0.TH) * marker->scale_y));
        xOffset = marker->flip_x * halfWidth;
        x0 = (s16)(s32)(marker->x - xOffset);
        yOffset = marker->flip_y * halfHeight;
        y0 = (s16)(s32)(marker->y - yOffset);
        x1 = (s16)(s32)(marker->x + xOffset);
        top = -224.0f + hud_warning_sbss_002022E0;
        y1 = (s16)(s32)(marker->y + yOffset);
        if (y0 < top) {
            y0 = (s16)(s32)top;
        }
        if (!(y0 <= 224.0f - hud_warning_sbss_002022E0)) {
            y0 = (s16)(s32)(224.0f - hud_warning_sbss_002022E0);
        }
        if (y1 < top) {
            y1 = (s16)(s32)top;
        }
        if (!(y1 <= 224.0f - hud_warning_sbss_002022E0)) {
            y1 = (s16)(s32)(224.0f - hud_warning_sbss_002022E0);
        }
        Hud_DrawQuad(x0, y0, x1, y1, color, 1, texture);
    }
}
