#include "common.h"
#include "game/mdl.h"
#include "sdk/libvu0.h"

void Mtx_Compose(Mtx *m, Vec *trans, Vec *rot, Vec *scale) {
    sceVu0CopyMatrix(m, &mtx_identity_001F2340);
    m->m[0].x = scale->x;
    m->m[1].y = scale->y;
    m->m[2].z = scale->z;
    sceVu0RotMatrixX(m, m, WRAP(rot->x));
    sceVu0RotMatrixZ(m, m, WRAP(rot->z));
    sceVu0RotMatrixY(m, m, WRAP(rot->y));
    sceVu0TransMatrix(m, m, trans);
}
