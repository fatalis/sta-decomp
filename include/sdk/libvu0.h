#ifndef SDK_LIBVU0_H
#define SDK_LIBVU0_H

#include "types.h"

void sceVu0CopyVector(void *, void *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0UnitMatrix(void *);
void sceVu0AddVector(void *, void *, void *);
void sceVu0SubVector(void *, void *, void *);
void sceVu0MulVector(void *, void *, void *);
void sceVu0ScaleVector(void *, void *, f32);
void sceVu0InterVector(void *, void *, void *, f32);
f32 sceVu0InnerProduct(void *, void *);
void sceVu0OuterProduct(void *, void *, void *);
void sceVu0Normalize(void *, void *);
void sceVu0ApplyMatrix(void *, void *, void *);
void sceVu0MulMatrix(void *, void *, void *);
void sceVu0TransMatrix(void *, void *, void *);
void sceVu0InversMatrix(void *, void *);
void sceVu0RotMatrixX(void *, void *, f32);
void sceVu0RotMatrixY(void *, void *, f32);
void sceVu0RotMatrixZ(void *, void *, f32);
void sceVu0CameraMatrix(void *, void *, void *, void *);

#endif
