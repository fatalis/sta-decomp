#include "m2c.h"
#include "game/math.h"
#include "game/gfx.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"

typedef struct {
    u8 lo : 3;
    u8 : 1;
    u8 hi : 3;
    u8 : 1;
} B8;

extern B8 screen_fx_update_sbss_00201F78[8];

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
    screen_fx_update_sbss_00201F78[0].lo = 4;
    screen_fx_update_sbss_00201F78[0].hi = 2;
    screen_fx_update_sbss_00201F78[1].lo = 5;
    screen_fx_update_sbss_00201F78[1].hi = 3;
    screen_fx_update_sbss_00201F78[2].lo = 0;
    screen_fx_update_sbss_00201F78[2].hi = 6;
    screen_fx_update_sbss_00201F78[3].lo = 1;
    screen_fx_update_sbss_00201F78[3].hi = 7;
    screen_fx_update_sbss_00201F78[4].lo = 5;
    screen_fx_update_sbss_00201F78[4].hi = 3;
    screen_fx_update_sbss_00201F78[5].lo = 4;
    screen_fx_update_sbss_00201F78[5].hi = 2;
    screen_fx_update_sbss_00201F78[6].lo = 1;
    screen_fx_update_sbss_00201F78[6].hi = 7;
    screen_fx_update_sbss_00201F78[7].lo = 0;
    screen_fx_update_sbss_00201F78[7].hi = 6;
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
