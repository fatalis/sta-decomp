#include "sdk/libvu0.h"
#include "game/math.h"
#include "game/mdl.h"

void Mdl_ScaleLightAlpha(MdlLights *lights, f32 alpha) {
    lights->col[0][3] = lights->col[0][3] * alpha;
    lights->col[1][3] = lights->col[1][3] * alpha;
    lights->col[2][3] = lights->col[2][3] * alpha;
    lights->col[3][3] = lights->col[3][3] * alpha;
    lights->unk_90[3] = lights->unk_90[3] * alpha;
}

void Mdl_LerpLightColors(MdlLights *lights, Vec *color, f32 t) {
    s32 i;
    f32 alpha;

    for (i = 0; i < 4; i++) {
        alpha = lights->col[i][3];
        sceVu0InterVector(lights->col[i], color, lights->col[i], t);
        lights->col[i][3] = alpha;
    }
    alpha = lights->unk_90[3];
    sceVu0InterVector(lights->unk_90, color, lights->unk_90, t);
    lights->unk_90[3] = alpha;
}
