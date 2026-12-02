#include "game/math.h"
#include "game/gfx.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14], gap at: 0x8. */

void ScreenFx_Update(f32 arg0) {
    f32 temp_f1;

    temp_f1 = screen_fx_002F19B0.filter_time + arg0;
    screen_fx_002F19B0.filter_time = temp_f1;
    if (!(temp_f1 <= screen_fx_002F19B0.filter_duration)) {
        screen_fx_002F19B0.filter_duration = 0.0f;
    }
    if (screen_fx_002F19B0.filter_duration == 0.0f) {
        sceVu0CopyVector(&screen_fx_002F19B0.filter, &screen_fx_002F19B0.filter_to);
    } else {
        sceVu0InterVector(&screen_fx_002F19B0.filter, &screen_fx_002F19B0.filter_from,
                &screen_fx_002F19B0.filter_to,
                1.0f - (screen_fx_002F19B0.filter_time / screen_fx_002F19B0.filter_duration));
    }
    if (screen_fx_002F19B0.flags.weather) {
        Weather_Update(arg0);
    }
}

void ScreenFx_Init(void) {
    Vec v;

    memset(&screen_fx_002F19B0, 0, sizeof(screen_fx_002F19B0));
    screen_fx_002F19B0.echo[0].buffer = 0;
    screen_fx_002F19B0.layer = 5;
    screen_fx_002F19B0.flags.color_filter = 1;
    screen_fx_002F19B0.unk_30 = 1000.0f;
    screen_fx_002F19B0.echo[1].buffer = 1;
    screen_fx_002F19B0.echo[0].alpha = 0x40;
    screen_fx_002F19B0.echo[0].alpha2 = 0x28;
    screen_fx_002F19B0.echo[0].dx = -8;
    screen_fx_002F19B0.echo[0].dy = -8;
    ScreenFx_InitEntry(&screen_fx_002F19B0.blur[0]);
    ScreenFx_InitEntry(&screen_fx_002F19B0.blur[1]);
    screen_fx_002F19B0.blur[1].buffer = 1;
    sceVu0CopyVector(&v, &zero_vec_003139A0);
    v.w = 128.0f;
    sceVu0CopyVector(&screen_fx_002F19B0.filter, &v);
    sceVu0CopyVector(&screen_fx_002F19B0.filter_to, &v);
    sceVu0CopyVector(&screen_fx_002F19B0.filter_from, &v);
    screen_fx_002F19B0.filter_time = 0;
    screen_fx_002F19B0.filter_duration = 0;
    screen_fx_update_sbss_00201F78.b[0].e0 = 4;
    screen_fx_update_sbss_00201F78.b[0].e1 = 2;
    screen_fx_update_sbss_00201F78.b[1].e0 = 5;
    screen_fx_update_sbss_00201F78.b[1].e1 = 3;
    screen_fx_update_sbss_00201F78.b[2].e0 = 0;
    screen_fx_update_sbss_00201F78.b[2].e1 = 6;
    screen_fx_update_sbss_00201F78.b[3].e0 = 1;
    screen_fx_update_sbss_00201F78.b[3].e1 = 7;
    screen_fx_update_sbss_00201F78.b[4].e0 = 5;
    screen_fx_update_sbss_00201F78.b[4].e1 = 3;
    screen_fx_update_sbss_00201F78.b[5].e0 = 4;
    screen_fx_update_sbss_00201F78.b[5].e1 = 2;
    screen_fx_update_sbss_00201F78.b[6].e0 = 1;
    screen_fx_update_sbss_00201F78.b[6].e1 = 7;
    screen_fx_update_sbss_00201F78.b[7].e0 = 0;
    screen_fx_update_sbss_00201F78.b[7].e1 = 6;
    Weather_RespawnParticle(0);
    Weather_RespawnParticle(1);
    screen_fx_002F19B0.weather.t = 0;
    screen_fx_002F19B0.flags.weather = 0;
    {
        Weather *w = &screen_fx_002F19B0.weather;

        w->color[0] = 0.5f;
        w->color[1] = 0.635f;
        w->color[2] = 0.5f;
        w->scale = 1.0f;
    }
}
