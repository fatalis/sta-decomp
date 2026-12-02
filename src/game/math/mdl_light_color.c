#include "game/math.h"
#include "game/mdl.h"

void Mdl_ScaleLightAlpha(MdlLights *lights, f32 alpha) {
    lights->col[0].w = lights->col[0].w * alpha;
    lights->col[1].w = lights->col[1].w * alpha;
    lights->col[2].w = lights->col[2].w * alpha;
    lights->col[3].w = lights->col[3].w * alpha;
    lights->extra_col.w = lights->extra_col.w * alpha;
}

void Mdl_LerpLightColors(MdlLights *lights, Vec *color, f32 t) {
    s32 i;
    f32 alpha;

    for (i = 0; i < 4; i++) {
        alpha = lights->col[i].w;
        sceVu0InterVector(&lights->col[i], color, &lights->col[i], t);
        lights->col[i].w = alpha;
    }

    alpha = lights->extra_col.w;
    sceVu0InterVector(&lights->extra_col, color, &lights->extra_col, t);
    lights->extra_col.w = alpha;
}
