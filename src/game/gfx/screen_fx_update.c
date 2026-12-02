#include "game/math.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"

void ScreenFx_Update(f32 dt) {
    f32 t;

    t = screen_effects.filter_time + dt;
    screen_effects.filter_time = t;
    if (!(t <= screen_effects.filter_duration)) {
        screen_effects.filter_duration = 0.0f;
    }
    if (screen_effects.filter_duration == 0.0f) {
        sceVu0CopyVector(&screen_effects.filter, &screen_effects.filter_to);
    } else {
        sceVu0InterVector(&screen_effects.filter, &screen_effects.filter_from,
                &screen_effects.filter_to,
                1.0f - (screen_effects.filter_time / screen_effects.filter_duration));
    }
    if (screen_effects.flags.weather) {
        Weather_Update(dt);
    }
}

void ScreenFx_Init(void) {
    Vec v;

    memset(&screen_effects, 0, sizeof(screen_effects));
    screen_effects.echo[0].buffer = 0;
    screen_effects.layer = 5;
    screen_effects.flags.color_filter = 1;
    screen_effects.shift_depth = 1000.0f;
    screen_effects.echo[1].buffer = 1;
    screen_effects.echo[0].alpha = 0x40;
    screen_effects.echo[0].alpha2 = 0x28;
    screen_effects.echo[0].dx = -8;
    screen_effects.echo[0].dy = -8;
    ScreenFx_InitRadialBlur(&screen_effects.blur[0]);
    ScreenFx_InitRadialBlur(&screen_effects.blur[1]);
    screen_effects.blur[1].buffer = 1;
    sceVu0CopyVector(&v, &vec_zero);
    v.w = 128.0f;
    sceVu0CopyVector(&screen_effects.filter, &v);
    sceVu0CopyVector(&screen_effects.filter_to, &v);
    sceVu0CopyVector(&screen_effects.filter_from, &v);
    screen_effects.filter_time = 0;
    screen_effects.filter_duration = 0;
    screen_dimx.b[0].e0 = 4;
    screen_dimx.b[0].e1 = 2;
    screen_dimx.b[1].e0 = 5;
    screen_dimx.b[1].e1 = 3;
    screen_dimx.b[2].e0 = 0;
    screen_dimx.b[2].e1 = 6;
    screen_dimx.b[3].e0 = 1;
    screen_dimx.b[3].e1 = 7;
    screen_dimx.b[4].e0 = 5;
    screen_dimx.b[4].e1 = 3;
    screen_dimx.b[5].e0 = 4;
    screen_dimx.b[5].e1 = 2;
    screen_dimx.b[6].e0 = 1;
    screen_dimx.b[6].e1 = 7;
    screen_dimx.b[7].e0 = 0;
    screen_dimx.b[7].e1 = 6;
    Weather_ResetGrid(0);
    Weather_ResetGrid(1);
    screen_effects.weather.t = 0;
    screen_effects.flags.weather = 0;
    {
        Weather *w = &screen_effects.weather;

        w->color[0] = 0.5f;
        w->color[1] = 0.635f;
        w->color[2] = 0.5f;
        w->scale = 1.0f;
    }
}
