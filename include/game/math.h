/* Declarations src/game/math/ owns (or that only it uses so far). */
#ifndef GAME_MATH_H
#define GAME_MATH_H

#include "common.h"

struct MdlLights;

/* Noise_Eval's parameters. */
typedef struct {
    u8 idx[4];
    u8 fbm;
    u8 fade_ends;
    u8 pad6[2];
    f32 fade_in;
    f32 fade_out;
    f32 base;
    f32 amp;
    f32 scale;
    f32 roughness;
} Noise;

typedef struct {
    f32 m[4][4];
} MtxF;

/* A 2D transform: a 2x2 matrix and a translation (Mtx2_Rotate/Mtx2_Mul build one,
 * Ui_DrawSprite takes one). */
typedef struct {
    f32 m[4];
    f32 x, y;
} Mtx2;

extern Vec vec_ones;
extern Vec axis_x;
extern Vec axis_y;
extern Vec axis_z;
extern Vec vec_origin;
extern Mtx mtx_identity;

f32 Approachf(f32 cur, f32 target, f32 rate);
void CosTable_Init(void);
f32 Lerpf(f32 a, f32 b, f32 t);
Mtx2 *Mtx2_Mul(Mtx2 *out, Mtx2 *a, Mtx2 *b);
Mtx2 *Mtx2_Rotate(Mtx2 *out, f32 angle);
void Mtx_LerpScaled(Vec *out, Vec *a, Vec *b, f32 t);
void Noise_Eval(Noise *noise, u32 count, f32 *out, f32 x, f32 lo, f32 hi);
f32 Noise_Fbm(f32 x, f32 h, f32 lacunarity, f32 octaves);
void Noise_InitWrap(void);
void Quat_FromAxisAngle(Vec *q, Vec *axis, f32 angle);
void Quat_Slerp(Vec *out, Vec *a, Vec *b, f32 t);
void Quat_ToMatrix(Mtx *out, Vec *q);
f32 Vec_YawAngle(Vec *v);
f32 CosTable_Lookup(f32 angle);
f32 Angle_Wrap2Pi(f32 angle);
f32 DegToRad(f32 deg);
void Mtx_AxisAngle(f32 *m, Vec *axis, f32 angle);
void Mtx_Compose(Mtx *m, Vec *trans, Vec *rot, Vec *scale);
void Mtx_FromTransform(Mtx *out, Mtx *in);
void Mtx_LerpNormalizeB(Mtx *out, Mtx *a, Mtx *b, f32 t);
void Mtx_LerpScaledB(Vec *out, Vec *a, Vec *b, f32 t);
void Mtx_LookDir(Mtx *m, f32 x, f32 y, f32 z);
void Mtx_RotateToward(Mtx *m, f32 x, f32 z);
void Mdl_ScaleLightAlpha(struct MdlLights *lights, f32 alpha);
void Mdl_LerpLightColors(struct MdlLights *lights, Vec *color, f32 t);
void Quat_ToMatrixB(f32 *m, Vec *q);
f32 Vec2_Angle(f32 *a, f32 *b);
f32 Vec_DistSqXZ(Vec *a, Vec *b);
f32 Vec_DistSq(Vec *a, Vec *b);
void Vec_GetYawPitchBetween(Vec *from, Vec *dir, Vec *to, f32 *out_yaw, f32 *out_pitch);
void Vec_Reflect(Vec *n, Vec *v, Vec *out);

extern f32 noise_grad1[];
extern s32 noise_perm[];
extern f32 noise_fbm_h;
extern f32 noise_fbm_norm;
extern s32 noise_fbm_first;

void Mtx_ToQuat(f32 *out, f32 (*mtx)[4]);
void Mtx_LerpNormalize(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4], f32 t);

extern f32 cosine_table[0x278];

void Noise_Init(void);
void Mtx_Lerp(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4], f32 t);

extern Vec vec_zero;
#endif
