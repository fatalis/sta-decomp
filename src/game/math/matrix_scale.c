#include "sdk/libvu0.h"
#include "game/math.h"
#include "game/mdl.h"

void Mdl_ScaleLightAlpha(MdlLights *l, f32 a) {
    l->col[0][3] = l->col[0][3] * a;
    l->col[1][3] = l->col[1][3] * a;
    l->col[2][3] = l->col[2][3] * a;
    l->col[3][3] = l->col[3][3] * a;
    l->unk_90[3] = l->unk_90[3] * a;
}

void Mdl_LerpLightColors(MdlLights *l, Vec *c, f32 t) {
    s32 i;
    f32 w;

    for (i = 0; i < 4; i++) {
        w = l->col[i][3];
        sceVu0InterVector(l->col[i], c, l->col[i], t);
        l->col[i][3] = w;
    }
    w = l->unk_90[3];
    sceVu0InterVector(l->unk_90, c, l->unk_90, t);
    l->unk_90[3] = w;
}
