#ifndef GAME_LIBVU0_H
#define GAME_LIBVU0_H

/* The libvu0 functions as the game calls them: on its own Vec and Mtx
   (include/common.h), which have the layout of sceVu0FVECTOR and
   sceVu0FMATRIX. The SDK's own prototypes are in sdk/libvu0.h. */
#include "common.h"
#include "game/math.h"
#include "sdk/libvu0_types.h"

void sceVu0ApplyMatrix(Vec *v0, Mtx *m0, Vec *v1);
void sceVu0MulMatrix(Mtx *m0, Mtx *m1, Mtx *m2);
void sceVu0OuterProduct(Vec *v0, Vec *v1, Vec *v2);
float sceVu0InnerProduct(Vec *v0, Vec *v1);
void sceVu0Normalize(Vec *v0, Vec *v1);
void sceVu0TransposeMatrix(Mtx *m0, Mtx *m1);
void sceVu0InversMatrix(Mtx *m0, Mtx *m1);
void sceVu0DivVector(Vec *v0, Vec *v1, float q);
void sceVu0DivVectorXYZ(Vec *v0, Vec *v1, float q);
void sceVu0InterVector(Vec *v0, Vec *v1, Vec *v2, float t);
void sceVu0AddVector(Vec *v0, Vec *v1, Vec *v2);
void sceVu0SubVector(Vec *v0, Vec *v1, Vec *v2);
void sceVu0MulVector(Vec *v0, Vec *v1, Vec *v2);
void sceVu0ScaleVector(Vec *v0, Vec *v1, float t);
void sceVu0TransMatrix(Mtx *m0, Mtx *m1, Vec *tv);
void sceVu0CopyVector(Vec *v0, Vec *v1);
void sceVu0CopyMatrix(Mtx *m0, Mtx *m1);
void sceVu0FTOI4Vector(sceVu0IVECTOR v0, Vec *v1);
void sceVu0FTOI0Vector(sceVu0IVECTOR v0, Vec *v1);
void sceVu0ITOF4Vector(Vec *v0, sceVu0IVECTOR v1);
void sceVu0ITOF0Vector(Vec *v0, sceVu0IVECTOR v1);
void sceVu0UnitMatrix(Mtx *m0);
void sceVu0RotMatrixZ(Mtx *m0, Mtx *m1, float rz);
void sceVu0RotMatrixX(Mtx *m0, Mtx *m1, float rx);
void sceVu0RotMatrixY(Mtx *m0, Mtx *m1, float ry);
void sceVu0RotMatrix(Mtx *m0, Mtx *m1, Vec *rot);
void sceVu0ClampVector(Vec *v0, Vec *v1, float min, float max);
void sceVu0CameraMatrix(Mtx *m, Vec *p, Vec *zd, Vec *yd);
void sceVu0NormalLightMatrix(Mtx *m, Vec *l0, Vec *l1, Vec *l2);
void sceVu0LightColorMatrix(Mtx *m, Vec *c0, Vec *c1, Vec *c2, Vec *a);
void sceVu0ViewScreenMatrix(Mtx *m, float scrz, float ax, float ay, float cx, float cy, float zmin,
        float zmax, float nearz, float farz);
void sceVu0DropShadowMatrix(Mtx *m, Vec *lp, int para, float a, float b, float c);
void sceVu0RotTransPersN(sceVu0IVECTOR *v0, Mtx *m0, Vec *v1, int n, int mode);
void sceVu0RotTransPers(sceVu0IVECTOR v0, Mtx *m0, Vec *v1, int mode);
void sceVu0CopyVectorXYZ(Vec *v0, Vec *v1);
void sceVu0InterVectorXYZ(Vec *v0, Vec *v1, Vec *v2, float r);
void sceVu0ScaleVectorXYZ(Vec *v0, Vec *v1, float s);
int sceVu0ClipScreen(Vec *v0);
int sceVu0ClipScreen3(Vec *v0, Vec *v1, Vec *v2);
int sceVu0ClipAll(Vec *minv, Vec *maxv, Mtx *ms, Vec *v0, int n);
void sceVpu0Reset(void);
#endif
