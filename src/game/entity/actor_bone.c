#include "game/gfx.h"
#include "game/entity.h"
#include "game/math.h"
#include "sdk/libvu0.h"

s32 Actor_GetBoneWorldMatrix(s32 actor_in, u8 idx, void *out_in) {
    Actor *actor = (Actor *)actor_in;
    Mtx *out = (Mtx *)out_in;
    Mtx flip;
    Vec pos;
    MdlInst *inst;
    MdlBone *bone;

    inst = actor->body->ctl.inst;
    bone = &((MdlBone *)((u8 *)((s32)inst + 0x40) +
                         sfx_all_sbss_00201F2C * (inst->bone_count * 0x140 + 0x200) +
                         0xC0))[idx + 1];
    if (bone != 0) {
        sceVu0CopyVector(&pos, &bone->m.m[3]);
        Mtx_AxisAngle(&flip, &bone->m.m[1], PI);
        sceVu0MulMatrix(out, &flip, bone);
        sceVu0CopyVector(&out->m[3], &pos);
        return 1;
    }
    return 0;
}

void Actor_GetDirNormalized(Actor *actor, f32 *out) {
    Mtx mtx;

    Actor_BuildRotMatrix(actor, &mtx);
    sceVu0CopyVector(out, &mtx.m[2]);
    out[1] = 0.0f;
    sceVu0Normalize(out, out);
}

void Actor_GetDir(void *actor, f32 *out) {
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
        sceVu0CopyVector(&out->m[3], ctl->body);
        out->m[3].w = 1.0f;
    } else {
        sceVu0CopyMatrix(out, &mtx_identity);
    }
}

MdlBone *Actor_GetBone(s32 actor_in, u32 idx_in) {
    Actor *actor = (Actor *)actor_in;
    u8 idx = (u8)idx_in;
    MdlInst *inst;

    inst = actor->body->ctl.inst;
    return &((MdlBone *)((u8 *)((s32)inst + 0x40) +
                         sfx_all_sbss_00201F2C * (inst->bone_count * 0x140 + 0x200) +
                         0xC0))[idx + 1];
}
