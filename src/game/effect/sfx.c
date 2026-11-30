#include "common.h"
#include "m2c.h"
#include "actor.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/fx.h"
typedef struct { s32 a, b; } P_Sfx_GetState_0_001672B0;
typedef struct { P_Sfx_GetState_0_001672B0 p[8]; } Q_Sfx_GetState_0_001672B0;
/* FxInstance, xE80 copied as one struct */
typedef struct { char pad[0x18A]; unsigned char : 1; unsigned char f : 1; char p[0xCF5]; Q_Sfx_GetState_0_001672B0 q; } Obj_Sfx_GetState_0_001672B0;
typedef struct { u128 a, b; } Q_Sfx_SetColor_0_00167670;
/* FxInstance, x150 copied as one struct */
typedef struct { char pad[0x150]; Q_Sfx_SetColor_0_00167670 q; char p170[0x19]; unsigned char : 7; unsigned char f : 1; } Obj_Sfx_SetColor_0_00167670;
typedef struct { char p[0x20]; f32 x20; f32 x24; f32 x28; char p2[4]; Vec t; } M;
typedef struct { u8 p:1; u8 v:1; } B_Sfx_SetTransform_1_001677C0;
typedef struct { f32 pad[8]; f32 x; f32 p1; f32 z; f32 p2; f32 v[4]; } S;
typedef struct { f32 x, y, z; u8 pad[0x30-12]; } C;
typedef struct { C c[2]; } CC;
extern char gSfxSystemBss_003407E0[];
extern s8 gMatrixFromData_001F2160[];
extern f32 gMatrixFromData_001F2170[];
extern FxParticle *gSfxSystemSbss_00201FC0;
extern CC *gSfxAllSbss_00201FD0;
extern u8 gSfxBss_003406D0[];
s32 Sfx_Release_1_00167030(char *p);
void Sfx_Free_1_001670E0(FxInstance *o);
void Sfx_RequestStop_1_00167240(FxInstance *o);
f32 Sfx_GetParam180_1_00167260(void *arg0);
void Sfx_SetParam180_1_00167270(void *arg0, f32 fparg0);
f32 Sfx_GetParam17C_1_00167280(void *arg0);
void Sfx_SetParam17C_1_00167290(void *arg0, f32 fparg0);
s32 Sfx_GetDataPtr_0_001672A0(s32 arg0);
s32 Sfx_GetState_0_001672B0(Obj_Sfx_GetState_0_001672B0 *o, Q_Sfx_GetState_0_001672B0 *q);
inline s32 has(void);
inline s32 sgn(f32 v);
void Sfx_AimMatrix_0_00167310(void *m0, f32 mx, f32 my);
void Sfx_ReleaseOwned_0_00167580(void *p);
s32 Sfx_GetOwner_1_001675D0(void *arg0);
void Sfx_SetOwner_1_00167600(void *a, void *p);
void Sfx_SetFlag_0_00167640(FxInstance *o, int v);
void Sfx_SetColor_0_00167670(Obj_Sfx_SetColor_0_00167670 *o, Q_Sfx_SetColor_0_00167670 *q);
void Sfx_GetMatrix_1_001676E0(void *src, f32 (*dst)[4]);
void Sfx_SetPosition_1_00167710(s32 arg0, f32 *arg1);
void Sfx_SetMatrixOrAim_0_00167740(void *a, void *b);
void Sfx_SetTransform_1_001677C0(s8 *arg0);
void Tex_Release_1_00177570(s32);
void Vec_GetYawPitchBetween_1_00146310(f32 *, f32 *, s8 *, f32 *, f32 *);
f32 fabsf(f32);
void sceVu0RotMatrixX(f32 (*)[4], f32 *, f32);
void sceVu0RotMatrixY(f32 (*)[4], f32 (*)[4], f32);
void sceVu0CopyMatrix(f32 (*)[4], f32 *);
void sceVu0CopyVector(f32 *, f32 *);
void sceVu0MulMatrix(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
s32 ActorList_FromHandle_1_001A5970(void *p);
void Mtx_RotateToward_0_00146140(void *, f32, f32);
void Mtx_FromTransform_0_00145FB0(S *);
void sceVu0AddVector(void *, void *, f32 *);

/* Sfx_Release_1_00167030 */
/* .bss, from the top down (CodeWarrior writes it in reverse) */
char D_0042C910[0xed0];

s32 Sfx_Release_1_00167030(char *p)
{
    FxInstance *o = (FxInstance *)p;
    if (p < gSfxSystemBss_003407E0 || p > D_0042C910)
        return 0;
    Sfx_Free_1_001670E0(o);
    o->active = 1;
    o->b4 = 1;
    o->stop = 1;
    return 1;
}

/* Sfx_Free_1_001670E0 */
void Sfx_Free_1_001670E0(FxInstance *o) {
    u32 n;
    u32 i;
    FxNode *s;

    if (o->active) {
        if (!o->b4) {
            n = o->nodeCount;
            for (i = 1; i < n; i++) {
                s = &o->nodes[i];
                switch (o->emitters[i]->type) {
                case 1:
                    if (s->x10) {
                        Tex_Release_1_00177570(s->x10);
                        s->x10 = 0;
                    }
                    break;
                case 2:
                    break;
                }
            }
        }
        o->active = 0;
        o->visible = 0;
        o->stop = 0;
        o->b4 = 0;
        o->b16 = 0;
    }
}

/* Sfx_RequestStop_1_00167240 */
/* Bitfield setter on an object's flag byte at 0x188. */


void Sfx_RequestStop_1_00167240(FxInstance *o)
{
    o->stop = 1;
}

/* Sfx_GetParam180_1_00167260 */
f32 Sfx_GetParam180_1_00167260(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x180);
}

/* Sfx_SetParam180_1_00167270 */
void Sfx_SetParam180_1_00167270(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x180) = fparg0;
}

/* Sfx_GetParam17C_1_00167280 */
f32 Sfx_GetParam17C_1_00167280(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x17C);
}

/* Sfx_SetParam17C_1_00167290 */
void Sfx_SetParam17C_1_00167290(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x17C) = fparg0;
}

/* Sfx_GetDataPtr_0_001672A0 */
s32 Sfx_GetDataPtr_0_001672A0(s32 arg0) {
    return arg0 + 0xE80;
}

/* Sfx_GetState_0_001672B0 */
s32 Sfx_GetState_0_001672B0(Obj_Sfx_GetState_0_001672B0 *o, Q_Sfx_GetState_0_001672B0 *q)
{
    if (!o)
        return 0;
    o->q = *q;
    o->f = 1;
    return 1;
}

/* Sfx_AimMatrix_0_00167310 */
#define WRAP(x) ((((3.1415927f + (x)) - 6.2831855f * (s32)(0.15915494f * (3.1415927f + (x)))) + ((3.1415927f + (x)) < 0.0f ? 6.2831855f : 0.0f)) - 3.1415927f)

inline s32 has(void) {
    s32 r = 0;
    if (gPlayerSbss_002022E4 != NULL && gPlayerSbss_002022E4->unk518 != NULL) {
        r = 1;
    }
    return r;
}

inline s32 sgn(f32 v) {
    s32 s = 1;
    if (v < 0.0f) {
        s = -1;
    }
    return s;
}

void Sfx_AimMatrix_0_00167310(void *m0, f32 mx, f32 my) {
    f32 *m;
    f32 a;
    f32 b;
    f32 t[4][4];
    f32 r[4][4];
    f32 x;
    f32 y;
    s32 s;

    if (m0 != NULL) {
        m = m0;
        Vec_GetYawPitchBetween_1_00146310(m + 12, m + 8, has() ? &gPlayerSbss_002022E4->body->ctl.pos : gMatrixFromData_001F2160, &a, &b);
        x = a;
        x = fabsf(x) < mx ? x : mx * (f32)(x < 0.0f ? -1 : 1);
        y = b;
        y = fabsf(y) < my ? y : my * (f32)(y < 0.0f ? -1 : 1);
        sceVu0RotMatrixX(r, gMatrixFromData_001F2170, WRAP(y));
        sceVu0RotMatrixY(r, r, WRAP(x));
        sceVu0CopyMatrix(t, m);
        sceVu0CopyVector(t[3], (f32 *)gMatrixFromData_001F2160);
        sceVu0MulMatrix(t, t, r);
        sceVu0CopyVector(m, t[0]);
        sceVu0CopyVector(m + 4, t[1]);
        sceVu0CopyVector(m + 8, t[2]);
    }
}

/* Sfx_ReleaseOwned_0_00167580 */
void Sfx_ReleaseOwned_0_00167580(void *p) {
    s32 id = ActorList_FromHandle_1_001A5970(p);
    s32 i = 0;
    FxInstance *e = gSfxSystemBss_003407E0;
    do {
        if ((s32)e->owner == (s32)id) {
            e->owner = 0;
        }
        i++;
        e++;
    } while (i < 0x100);
}

/* Sfx_GetOwner_1_001675D0 */
s32 Sfx_GetOwner_1_001675D0(void *arg0) {
    s32 *temp_2;

    if (arg0 == NULL) {
        return 0;
    }
    temp_2 = M2C_FIELD(arg0, s32 **, 0x170);
    if (temp_2 != NULL) {
        return *temp_2;
    }
    return 0;
}

/* Sfx_SetOwner_1_00167600 */
void Sfx_SetOwner_1_00167600(void *a, void *p) { FxInstance *o = a; if (a && p) o->owner = (s32 *)ActorList_FromHandle_1_001A5970(p); }

/* Sfx_SetFlag_0_00167640 */
void Sfx_SetFlag_0_00167640(FxInstance *o, int v)
{
    if (o)
        o->b2 = v;
}

/* Sfx_SetColor_0_00167670 */
void Sfx_SetColor_0_00167670(Obj_Sfx_SetColor_0_00167670 *o, Q_Sfx_SetColor_0_00167670 *q)
{
    if (o) {
        if (q) {
            o->q = *q;
            o->f = 1;
            return;
        }
        {
            int v = 0;
            o->f = v;
        }
    }
}

/* Sfx_GetMatrix_1_001676E0 */

void Sfx_GetMatrix_1_001676E0(void *src, f32 (*dst)[4])
{
    f32 (*m)[4] = src;
    if (src)
        sceVu0CopyMatrix(dst, m);
}

/* Sfx_SetPosition_1_00167710 */

void Sfx_SetPosition_1_00167710(s32 arg0, f32 *arg1) {
    if (arg0 != 0) {
        sceVu0CopyVector((f32 *)(arg0 + 0x30), arg1);
    }
}

/* Sfx_SetMatrixOrAim_0_00167740 */
void Sfx_SetMatrixOrAim_0_00167740(void *a, void *b) {
M *arg1 = b; FxInstance *arg0 = a; if (a != NULL) { if (arg0->header->aim) { Mtx_RotateToward_0_00146140(arg0, arg1->x20, arg1->x28); sceVu0CopyVector(&arg0->m.m[3], &arg1->t); return; } sceVu0CopyMatrix(arg0, arg1); }
}

/* Sfx_SetTransform_1_001677C0 */

void Sfx_SetTransform_1_001677C0(s8 *arg0) {
    S s;

    if (arg0 != NULL) {
        Mtx_FromTransform_0_00145FB0(&s);
        if (arg0 != NULL) {
            if (((B_Sfx_SetTransform_1_001677C0 *)(*(s8 **)(arg0 + 0x210) + 0x94))->v) {
                Mtx_RotateToward_0_00146140(arg0, s.x, s.z);
                sceVu0CopyVector(arg0 + 0x30, s.v);
                return;
            }
            sceVu0CopyMatrix(arg0, &s);
        }
    }
}

/* Sfx_OffsetAll_1_00167850 */

void Sfx_OffsetAll_1_00167850(f32 *arg0) {
    s32 i;
    FxInstance *a;

    a = gSfxSystemBss_003407E0;
    for (i = 0; i < 0x100; i++, a++) {
        if (a->x188 & 1) {
            sceVu0AddVector(&a->m.m[3], &a->m.m[3], arg0);
            a->m.m[3].w = 1.0f;
        }
    }
    sceVu0CopyVector(gSfxBss_003406D0, arg0);
    for (i = 0; i < gSfxSystemSbss_00201FAC; i++) {
        if (gSfxSystemSbss_00201FC0[i].active && !gSfxSystemSbss_00201FC0[i].local) {
            sceVu0AddVector(&gSfxSystemSbss_00201FC0[i], &gSfxSystemSbss_00201FC0[i], arg0);
            sceVu0AddVector(&gSfxSystemSbss_00201FC0[i].x100, &gSfxSystemSbss_00201FC0[i].x100, arg0);
            gSfxAllSbss_00201FD0[i].c[gSfxAllSbss_00201F2C].x += arg0[0];
            gSfxAllSbss_00201FD0[i].c[gSfxAllSbss_00201F2C].y += arg0[1];
            gSfxAllSbss_00201FD0[i].c[gSfxAllSbss_00201F2C].z += arg0[2];
        }
    }
}
