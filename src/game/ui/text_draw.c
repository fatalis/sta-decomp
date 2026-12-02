#include "sdk/string.h"
#include "game/ui.h"

void Text_DrawSpaced(
        f32 x, f32 y, s32 spacing, const char *str, u32 align, UiColor color, f32 scale) {
    TextParam t;

    if (str == 0) {
        return;
    }

    TextParam_Init(&t, str, strlen(str));
    t.x = x;
    t.y = y;
    t.spacing = spacing;
    t.align = align;
    t.width_scale = 1.0f;
    t.scale = scale;
    t.fade_time = 4096.0f;
    Text_Render(&t, color);
}

void Text_Draw(f32 x, f32 y, const char *str, s32 align, UiColor color, f32 scale) {
    TextParam t;

    if (str != NULL) {
        TextParam_Init(&t, str, strlen(str));
        t.width_scale = 1.0f;
        t.align = align;
        t.x = x;
        t.y = y;
        t.fade_time = 4096.0f;
        t.scale = scale;
        Text_Render(&t, color);
    }
}

void Text_DrawFixedPitch(
        f32 x, f32 y, const char *str, u32 align, s32 spacing, UiColor color, f32 scale) {
    TextParam t;

    if (str == 0) {
        return;
    }

    TextParam_Init(&t, str, strlen(str));
    t.x = x;
    t.y = y;
    t.align = align;
    t.width_scale = 1.0f;
    t.scale = scale;
    t.fade_time = 4096.0f;
    t.fixed_pitch = 1;
    t.spacing = spacing;
    Text_Render(&t, color);
}
