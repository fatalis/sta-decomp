#include "game/math.h"
#include "game/mdl.h"

void Mdl_ScaleLightAlpha(MdlLights *lights, f32 alpha) {
    lights->col[0][3] = lights->col[0][3] * alpha;
    lights->col[1][3] = lights->col[1][3] * alpha;
    lights->col[2][3] = lights->col[2][3] * alpha;
    lights->col[3][3] = lights->col[3][3] * alpha;
    lights->extra_col[3] = lights->extra_col[3] * alpha;
}

void Mdl_LerpLightColors(MdlLights *lights, Vec *color, f32 t) {
    s32 i;
    f32 alpha;

    for (i = 0; i < 4; i++) {
        alpha = lights->col[i][3];
        sceVu0InterVector(lights->col[i], color, lights->col[i], t);
        lights->col[i][3] = alpha;
    }

    alpha = lights->extra_col[3];
    sceVu0InterVector(lights->extra_col, color, lights->extra_col, t);
    lights->extra_col[3] = alpha;
}
