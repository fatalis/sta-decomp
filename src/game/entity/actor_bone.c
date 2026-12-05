#include "game/gfx.h"
#include "game/entity.h"
#include "game/vu0.h"

s32 Actor_GetBoneWorldMatrix(Actor *actor, u8 idx, Mtx *out) {
    Mtx flip;
    Vec pos;
    MdlInst *inst;
    MdlBone *bone;

    inst = actor->body->ctl.inst;
    bone = &((MdlFrame *)((idx + 1) * sizeof(MdlBone) + (sptr)MDL_FRAME(inst, gs_dbuff_index)))
                    ->bones[0];
    if (bone != 0) {
        sceVu0CopyVector(&pos, &bone->m.m[3]);
        Mtx_AxisAngle(&flip, &bone->m.m[1], PI);
        sceVu0MulMatrix(out, &flip, (Mtx *)bone);
        sceVu0CopyVector(&out->m[3], &pos);

        return 1;
    }

    return 0;
}

void Actor_GetDirNormalized(Actor *actor, Vec *out) {
    Mtx mtx;

    Actor_BuildRotMatrix(actor, &mtx);
    sceVu0CopyVector(out, &mtx.m[2]);
    out->y = 0.0f;
    sceVu0Normalize(out, out);
}

void Actor_GetDir(void *actor, Vec *out) {
    Mtx mtx;

    Actor_BuildRotMatrix(actor, &mtx);
    sceVu0CopyVector(out, &mtx.m[2]);
}

void Actor_BuildRotMatrix(Actor *actor, Mtx *out) {
    ActorCtl *ctl;

    if (actor != NULL) {
        ctl = &actor->body->ctl;
        sceVu0RotMatrixX(out, &mtx_identity, WRAP(WRAP(ctl->body->rot.x)));
        sceVu0RotMatrixY(out, out, WRAP(WRAP(PI + ctl->body->rot.y)));
        sceVu0CopyVector(&out->m[3], (Vec *)ctl->body);
        out->m[3].w = 1.0f;
    } else {
        sceVu0CopyMatrix(out, &mtx_identity);
    }
}

MdlBone *Actor_GetBone(Actor *actor, u32 idx_in) {
    u8 idx = (u8)idx_in;
    MdlInst *inst;

    inst = actor->body->ctl.inst;

    return &((MdlFrame *)((idx + 1) * sizeof(MdlBone) + (sptr)MDL_FRAME(inst, gs_dbuff_index)))
                    ->bones[0];
}

f32 Vec_Distance(Vec *a, Vec *b) {
    Vec dist;

    VU0_DIST(&dist, a, b);

    return dist.x;
}
