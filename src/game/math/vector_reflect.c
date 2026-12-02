#include "common.h"
#include "game/libvu0.h"

void Vec_Reflect(Vec *n, Vec *v, Vec *out) {
    sceVu0ScaleVector(out, n, 2.0f * sceVu0InnerProduct(n, v));
    sceVu0SubVector(out, out, v);
}
