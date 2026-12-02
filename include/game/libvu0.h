#ifndef GAME_LIBVU0_H
#define GAME_LIBVU0_H

/* The libvu0 functions as the game calls them: on its own Vec and Mtx
   (include/common.h), which have the layout of sceVu0FVECTOR and
   sceVu0FMATRIX. The SDK's own prototypes are in sdk/libvu0.h. */
#include "common.h"
#include "game/math.h"
#include "sdk/libvu0_types.h"

/* A vector or matrix argument. Game code holds vectors both as Vec and as
   float[4] (sceVu0FVECTOR), so a modern compiler gets transparent unions that
   take either without a cast; the retail compilers get plain pointers. */
#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 4)
typedef union {
    Vec *v;
    Float4 *q;
    float *f;
    float (*fv)[4]; /* sceVu0FVECTOR * */
} Vu0Vec __attribute__((transparent_union));

typedef union {
    Mtx *m;
    MtxF *mf;
    Vec *rows; /* Vec[4] */
    float (*f)[4];
    float *p;
} Vu0Mtx __attribute__((transparent_union));
#else
typedef Vec *Vu0Vec;
typedef Mtx *Vu0Mtx;
#endif

void sceVu0ApplyMatrix(Vu0Vec v0, Vu0Mtx m0, Vu0Vec v1);
void sceVu0MulMatrix(Vu0Mtx m0, Vu0Mtx m1, Vu0Mtx m2);
void sceVu0OuterProduct(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2);
float sceVu0InnerProduct(Vu0Vec v0, Vu0Vec v1);
void sceVu0Normalize(Vu0Vec v0, Vu0Vec v1);
void sceVu0TransposeMatrix(Vu0Mtx m0, Vu0Mtx m1);
void sceVu0InversMatrix(Vu0Mtx m0, Vu0Mtx m1);
void sceVu0DivVector(Vu0Vec v0, Vu0Vec v1, float q);
void sceVu0DivVectorXYZ(Vu0Vec v0, Vu0Vec v1, float q);
void sceVu0InterVector(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2, float t);
void sceVu0AddVector(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2);
void sceVu0SubVector(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2);
void sceVu0MulVector(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2);
void sceVu0ScaleVector(Vu0Vec v0, Vu0Vec v1, float t);
void sceVu0TransMatrix(Vu0Mtx m0, Vu0Mtx m1, Vu0Vec tv);
void sceVu0CopyVector(Vu0Vec v0, Vu0Vec v1);
void sceVu0CopyMatrix(Vu0Mtx m0, Vu0Mtx m1);
void sceVu0FTOI4Vector(sceVu0IVECTOR v0, Vu0Vec v1);
void sceVu0FTOI0Vector(sceVu0IVECTOR v0, Vu0Vec v1);
void sceVu0ITOF4Vector(Vu0Vec v0, sceVu0IVECTOR v1);
void sceVu0ITOF0Vector(Vu0Vec v0, sceVu0IVECTOR v1);
void sceVu0UnitMatrix(Vu0Mtx m0);
void sceVu0RotMatrixZ(Vu0Mtx m0, Vu0Mtx m1, float rz);
void sceVu0RotMatrixX(Vu0Mtx m0, Vu0Mtx m1, float rx);
void sceVu0RotMatrixY(Vu0Mtx m0, Vu0Mtx m1, float ry);
void sceVu0RotMatrix(Vu0Mtx m0, Vu0Mtx m1, Vu0Vec rot);
void sceVu0ClampVector(Vu0Vec v0, Vu0Vec v1, float min, float max);
void sceVu0CameraMatrix(Vu0Mtx m, Vu0Vec p, Vu0Vec zd, Vu0Vec yd);
void sceVu0NormalLightMatrix(Vu0Mtx m, Vu0Vec l0, Vu0Vec l1, Vu0Vec l2);
void sceVu0LightColorMatrix(Vu0Mtx m, Vu0Vec c0, Vu0Vec c1, Vu0Vec c2, Vu0Vec a);
void sceVu0ViewScreenMatrix(Vu0Mtx m, float scrz, float ax, float ay, float cx, float cy,
        float zmin, float zmax, float nearz, float farz);
void sceVu0DropShadowMatrix(Vu0Mtx m, Vu0Vec lp, int para, float a, float b, float c);
void sceVu0RotTransPersN(sceVu0IVECTOR *v0, Vu0Mtx m0, Vu0Vec v1, int n, int mode);
void sceVu0RotTransPers(sceVu0IVECTOR v0, Vu0Mtx m0, Vu0Vec v1, int mode);
void sceVu0CopyVectorXYZ(Vu0Vec v0, Vu0Vec v1);
void sceVu0InterVectorXYZ(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2, float r);
void sceVu0ScaleVectorXYZ(Vu0Vec v0, Vu0Vec v1, float s);
int sceVu0ClipScreen(Vu0Vec v0);
int sceVu0ClipScreen3(Vu0Vec v0, Vu0Vec v1, Vu0Vec v2);
int sceVu0ClipAll(Vu0Vec minv, Vu0Vec maxv, Vu0Mtx ms, Vu0Vec v0, int n);
void sceVpu0Reset(void);
#endif
