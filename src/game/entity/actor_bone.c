#include "common.h"
#include "game/data.h"
#include "actor.h"
typedef struct { Mtx m; u8 pad[0x100]; } Bone;
typedef struct { f32 a[8]; f32 v[4]; f32 b[4]; } T;
extern Mtx gMatrixFromData_001F2170;
s32 Actor_GetBoneWorldMatrix_0_001464A0(Actor *a, u8 idx, Mtx *out);
void Actor_GetDirNormalized_0_00146570(void *a, f32 *v);
void Actor_GetDir_1_001465C0(void *a, f32 *v);
void Actor_BuildRotMatrix_0_00146600(Actor *a, Mtx *m);
Bone* Actor_GetBone_0_001468F0(Actor *a, u8 idx);
void sceVu0CopyVector(void *, void *);
void Mtx_AxisAngle_2_0015EBB0(f32, Mtx *, Vec *);
void sceVu0MulMatrix(Mtx *, Mtx *, Bone *);
void sceVu0Normalize(f32 *v0, f32 *v1);
void sceVu0RotMatrixY(f32, Mtx *, Mtx *);
void sceVu0RotMatrixX(f32, Mtx *, Mtx *);
void sceVu0CopyMatrix(Mtx *, Mtx *);

/* Actor_GetBoneWorldMatrix_0_001464A0 */

s32 Actor_GetBoneWorldMatrix_0_001464A0(Actor *a, u8 idx, Mtx *out) {
    Mtx m;
    Vec v;
    MdlInst *h;
    Bone *b;
    h = a->body->ctl.inst;
    b = &((Bone *)((u8 *)((s32)h + 0x40) + gSfxAllSbss_00201F2C * (h->boneCount * 0x140 + 0x200) + 0xC0))[idx + 1];
    if (b != 0) {
        sceVu0CopyVector(&v, &b->m.m[3]);
        Mtx_AxisAngle_2_0015EBB0(3.1415927f, &m, &b->m.m[1]);
        sceVu0MulMatrix(out, &m, b);
        sceVu0CopyVector(&out->m[3], &v);
        return 1;
    }
    return 0;
}

/* Actor_GetDirNormalized_0_00146570 */

void Actor_GetDirNormalized_0_00146570(void *a, f32 *v)
{
    T t;
    Actor_BuildRotMatrix_0_00146600(a, (void *)&t);
    sceVu0CopyVector(v, t.v);
    v[1] = 0.0f;
    sceVu0Normalize(v, v);
}

/* Actor_GetDir_1_001465C0 */

void Actor_GetDir_1_001465C0(void *a, f32 *v)
{
    T t;
    Actor_BuildRotMatrix_0_00146600(a, (void *)&t);
    sceVu0CopyVector(v, t.v);
}

/* Actor_BuildRotMatrix_0_00146600 */
#define WRAP(x) ((((3.1415927f + (x)) - 6.2831855f * (s32)(0.15915494f * (3.1415927f + (x)))) + ((3.1415927f + (x)) < 0.0f ? 6.2831855f : 0.0f)) - 3.1415927f)

void Actor_BuildRotMatrix_0_00146600(Actor *a, Mtx *m) {
    ActorCtl *s;
    if (a != NULL) {
        s = &a->body->ctl;
        sceVu0RotMatrixX(WRAP(WRAP(s->body->rot.x)), m, &gMatrixFromData_001F2170);
        sceVu0RotMatrixY(WRAP(WRAP(3.1415927f + s->body->rot.y)), m, m);
        sceVu0CopyVector(&m->m[3], s->body);
        m->m[3].w = 1.0f;
    } else {
        sceVu0CopyMatrix(m, &gMatrixFromData_001F2170);
    }
}

/* Actor_GetBone_0_001468F0 */
Bone *Actor_GetBone_0_001468F0(Actor *a, u8 idx) {
    MdlInst *h;
    h = a->body->ctl.inst;
    return &((Bone *)((u8 *)((s32)h + 0x40) + gSfxAllSbss_00201F2C * (h->boneCount * 0x140 + 0x200) + 0xC0))[idx + 1];
}
