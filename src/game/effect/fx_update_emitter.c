#include "common.h"
#include "game/fx.h"
typedef union { s16 h; Flags8 f; } S;
typedef struct { u8 p[0x7C]; s8 c; u8 q[3]; } TE;
typedef struct {
    f32 x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; u32 x28; u8 p2C; Flags8 x2D;
} R;
extern FxParticle *gSfxSystemSbss_00201FC0;
extern Vec gMatrixFromData_001F2140;
extern Vec gMatrixFromData_001F2150;
extern Vec gMatrixFromData_001F2160;
S FxTable_GetEntry_0_0014D8A0(u16);
void FxTable_CallB_0_0014D940(u16, FxParticle *, f32);
void Fx_GetWorldMatrix_1_00163C80(FxParticle *, Mtx *);
void Fx_GetWorldPos_1_00163D90(FxParticle *, Vec *);
void sceVu0CopyVector(Vec *, Vec *);
void sceVu0CopyMatrix(Mtx *, Mtx *);
void Fx_EvalCurveVec_1_001631E0(f32, void *, void *, FxMod *, s8 *, f32, s32);
void Fx_EvalCurve_1_00163700(f32, void *, void *, FxMod *, s8 *, f32, s32);
f32 DegToRad_3_00161030(f32);
f32 Angle_Wrap2Pi_3_001462D0(f32);
void sceVu0ApplyMatrix(Vec *, Mtx *, Vec *);
void sceVu0OuterProduct(Vec *, Vec *, Vec *);
void sceVu0ScaleVector(Vec *, Vec *, f32);
void sceVu0AddVector(Vec *, Vec *, Vec *);
void sceVu0SubVector(Vec *, Vec *, Vec *);
f32 sceVu0InnerProduct(Vec *, Vec *);
void Mtx_LookDir_1_00146020(Mtx *, f32, f32, f32);
f32 Angle_Wrap2PiB_2_00146B90(f32);
void Fx_UpdateChildrenEx_1_001629E0(FxParticle *, s8, s32, f32);
s32 Attack_TraceProjectile_0_001D22E0(FxParticle *, f32);
f32 sqrtf(f32);
static inline FxEmitter *ent(FxInstance **t, u16 *i) { return (*t)->emitters[*i]; }
static inline u32 cv(f32 x, s32 s) { x = 255.0f * x / 255.0f; return (u32)x << s; }
static inline f32 u2f(u32 x) { return x; }

static inline void uv(R *r, FxParticle *o, FxEmitter *a, u8 kk) {
    u16 cols;
    u16 rows;
    u16 col;
    u16 row;
    s32 n;
    u16 tw;
    u16 th;
    u16 nf;
    tw = a->x20;
    th = a->x22;
    nf = a->x24;
    cols = (u16)(1 << a->x12w) / tw;
    rows = (u16)(1 << a->x12h) / th;
    n = o->x84;
    if (nf) n %= nf * 2;
    if (kk == 2 && nf <= n) n = nf * 2 - n - 1;
    col = n % cols;
    row = (n / cols) % rows;
    r->x10 = 0.5f + col * tw;
    r->x14 = 0.5f + row * th;
    r->x18 = (col + 1) * tw - 0.5f;
    r->x1C = (row + 1) * th - 0.5f;
}

s32 Fx_UpdateEmitter_0_00160370(FxParticle *o, R *r, f32 dt) {
    Vec prev;
    Mtx m1;
    Vec v1C0;
    Vec v1B0;
    Mtx m2;
    Vec v160;
    Vec v150;
    Vec v140;
    Vec v130;
    Vec pos;
    Mtx m3;
    Mtx m4;
    S fl;
    S tmp;
    FxInstance *t;
    u16 bits;
    FxMod *base;
    s8 *fr;
    s32 neg;
    FxEmitter *a;
    FxParticle *p;
    f32 tm;
    f32 tot;
    s32 ret;
    s32 k;
    u16 cols;
    u16 rows;
    u16 col;
    u16 row;
    s32 n;
    f32 ang;
    f32 c;
    s8 ch;
    s32 packedColor;
    u32 channel;
    u8 kk;
    s32 kq;
    u16 tw;
    u16 th;
    u16 nf;

    a = o->inst->emitters[o->node];
    t = *(FxInstance * volatile *)&o->inst;
    tmp = FxTable_GetEntry_0_0014D8A0(a->proc);
    fl = tmp;
    if (o->dead) return 1;
    if (o->b4) {
        if (u2f(a->period) * 0.033333335f < o->time) {
            o->time = 0.0f;
            o->emitted[0] = 0;
            o->emitted[1] = 0;
            o->emitted[2] = 0;
            o->emitted[3] = 0;
            o->emitted[4] = 0;
            o->emitted[5] = 0;
            o->emitted[6] = 0;
            o->emitted[7] = 0;
        }
        if (o->inst->stop == 1) return 1;
    } else {
        o->life -= dt;
        if (o->life < 0.0f) return 1;
    }
    p = (o->parent == 0xFFFF) ? NULL : &gSfxSystemSbss_00201FC0[o->parent];
    if (p != NULL && p->dead) {
        if (o->local) {
            Fx_GetWorldMatrix_1_00163C80(o, &m1);
            Fx_GetWorldPos_1_00163D90(o, &v1C0);
            sceVu0CopyVector(&o->pos, &m1.m[3]);
            sceVu0CopyVector(&o->vel, &v1C0);
            sceVu0CopyMatrix(&o->m, &m1);
            sceVu0CopyVector(&o->m.m[3], &gMatrixFromData_001F2160);
            o->local = 0;
        }
        if (o->b6) return 1;
        o->parent = 0xFFFF;
    }
    base = a->mods;
    fr = (s8 *)&base[a->x4];
    fr = a->b1 ? fr + 0x40 : fr;
    fr = a->b2 ? fr + 0xA0 : fr;
    tm = o->time;
    neg = !(0.0f < a->rate.v);
    tot = u2f(a->period);
    bits = a->x2A;
    if (bits & 0x1) Fx_EvalCurveVec_1_001631E0(tm, &o->v70, &a->x74, base, fr, tot, neg);
    if (bits & 0x2) Fx_EvalCurveVec_1_001631E0(tm, &o->v30, &a->x84, base, fr, tot, neg);
    if (bits & 0x8) Fx_EvalCurveVec_1_001631E0(tm, &o->v40, &a->x9C, base, fr, tot, neg);
    if (bits & 0x80) Fx_EvalCurveVec_1_001631E0(tm, &o->x20, &a->xC4, base, fr, tot, neg);
    if (bits & 0x100) Fx_EvalCurveVec_1_001631E0(tm, &o->v50, &a->xD4, base, fr, tot, neg);
    if (bits & 0x10) Fx_EvalCurve_1_00163700(tm, &o->v40.w, &a->xAC, base, fr, tot, neg);
    if (bits & 0x20) Fx_EvalCurve_1_00163700(tm, &o->x80, &a->xB4, base, fr, tot, neg);
    if (bits & 0x40) Fx_EvalCurve_1_00163700(tm, &o->x84, &a->xBC, base, fr, tot, neg);
    if (bits & 0x200) Fx_EvalCurve_1_00163700(tm, &o->v60.x, &a->xE4, base, fr, tot, neg);
    if (bits & 0x400) Fx_EvalCurve_1_00163700(tm, &o->v60.y, &a->xEC, base, fr, tot, neg);
    if (bits & 0x800) Fx_EvalCurve_1_00163700(tm, &o->v60.z, &a->xF4, base, fr, tot, neg);
    if (bits & 0x1000) Fx_EvalCurve_1_00163700(tm, &o->v60.w, &a->xFC, base, fr, tot, neg);
    if (bits & 0x4) {
        Fx_EvalCurve_1_00163700(tm, &o->v30.w, &a->x94, base, fr, tot, neg);
        o->v30.w = DegToRad_3_00161030(o->v30.w);
    }
    FxTable_CallB_0_0014D940(a->proc, o, dt);
    if (!(t->x18A & 1)) return 0;
    if (!fl.f.f.b1 && a->type != 2) {
        c = t->x180;
        r->x20 = o->v70.x * c;
        r->x24 = o->v70.y * c;
    }
    k = fl.f.f.b0;
    if (!k && o->v30.w != 0.0f) {
        o->angle += o->v30.w * dt;
        o->angle = Angle_Wrap2Pi_3_001462D0(o->angle);
    }
    if (!k) {
        sceVu0CopyVector(&prev, &o->pos);
        if (o->x20 || o->x24 || o->x28) {
            if (0.999f < o->m.m[2].y || o->m.m[2].y < -0.999f) {
                sceVu0CopyVector(&v1B0, (Vec *)&o->x20);
            } else {
                sceVu0ApplyMatrix(&m2.m[2], &o->m, &gMatrixFromData_001F2150);
                sceVu0OuterProduct(&m2.m[0], &gMatrixFromData_001F2140, &m2.m[2]);
                sceVu0CopyVector(&m2.m[1], &gMatrixFromData_001F2140);
                sceVu0CopyVector(&m2.m[3], &gMatrixFromData_001F2160);
                sceVu0ApplyMatrix(&v1B0, &m2, (Vec *)&o->x20);
            }
            sceVu0ScaleVector(&v160, &v1B0, dt);
            sceVu0AddVector(&o->vel, &v160, &o->vel);
        }
        sceVu0ScaleVector(&v150, &o->vel, -0.01f * o->x80);
        sceVu0AddVector(&o->vel, &v150, &o->vel);
        sceVu0ScaleVector(&v140, &o->vel, dt);
        sceVu0AddVector(&o->pos, &v140, &o->pos);
    }
    if (!fl.f.f.b2 && a->b3) {
        sceVu0SubVector(&v130, &o->pos, &prev);
        if (sqrtf(sceVu0InnerProduct(&v130, &v130)) != 0.0f) {
            Mtx_LookDir_1_00146020(&o->m, v130.x, v130.y, v130.z);
        }
    }
    if (o->local) {
        Fx_GetWorldMatrix_1_00163C80(o, &m3);
        sceVu0CopyVector(&pos, &m3.m[3]);
    } else {
        sceVu0CopyVector(&pos, &o->pos);
    }
    r->x0 = pos.x;
    r->x4 = pos.y;
    r->x8 = pos.z;
    if (a->type != 2) {
        ang = 6.2831855f - o->angle;
        if ((s32)(0.31830987f * ang) % 2) {
            r->xC = -Angle_Wrap2PiB_2_00146B90(ang);
            r->x2D.f.b4 = 0;
        } else {
            r->xC = Angle_Wrap2PiB_2_00146B90(ang);
            r->x2D.f.b4 = 1;
        }
    }
    kq = a->x12k;
    if (kq) {
        kk = kq;
        uv(r, o, a, kk);
    }
    if (!(t->x17C == 1.0f) || o->b3 || (a->x2A & 0x18)) {
        packedColor = cv(t->x17C * (o->v40.w * *(f32 *)((u8 *)t->emitters[0] + 0x8C)), 24);
        packedColor |= cv(o->v40.z, 16);
        channel = cv(o->v40.y, 8);
        packedColor = channel | packedColor;
        channel = cv(o->v40.x, 0);
        r->x28 = channel | packedColor;
    }
    if (t->b2) {
        ch = ((TE *)((u8 *)t + 0x200))[o->node].c;
        if (ch) Fx_UpdateChildrenEx_1_001629E0(o, ch, 0, dt);
    }
    ret = a->b1 ? Attack_TraceProjectile_0_001D22E0(o, dt) : 0;
    if (o->local) {
        Fx_GetWorldMatrix_1_00163C80(o, &m4);
        sceVu0CopyVector(&o->x100, &m4.m[3]);
    } else {
        sceVu0CopyVector(&o->x100, &o->pos);
    }
    o->time += dt;
    return ret;
}
