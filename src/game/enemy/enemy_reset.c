#include "game/gfx.h"
#include "game/math.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"

void Enemy_ShowPart(Actor *actor, u8 idx) {
    MdlInst *inst;
    s32 off;
    s32 zero;
    u8 *data;

    inst = *actor->body->inst;
    data = inst->data;
    off = (actor->part_defs[idx]->bone + 1) * 0x140;
    zero = 0;
    ((Flags8 *)(data + off))[0x1F8].f.b4 = zero;
    ((Flags8 *)(data + (inst->bone_count * 0x140 + 0x200) + off))[0x1F8].f.b4 = zero;
}

void Enemy_ScatterPart(Actor *actor, u8 idx) {
    u8 *other_frame;
    ActorPart *part;
    u8 *cur_frame;
    s32 off;
    u8 parent;
    s32 stride;
    u8 *parent_mtx;
    s32 bone;
    Vec *row1;
    u8 *other_bone;
    Vec *row2;
    MdlInst *inst;
    MdlBoneFlags *flags;
    u8 *parent_ref;
    Mtx mtx;
    Vec velocity;
    Vec spin_axis;
    Vec rand_y;
    Vec rand_z;
    Vec drift;

    part = &actor->parts[idx];
    bone = actor->part_defs[idx]->bone;
    inst = *actor->body->inst;
    stride = inst->bone_count * 0x140 + 0x200;
    cur_frame = (u8 *)((s32)inst->data + gs_dbuff_index * stride);
    other_frame = (u8 *)((s32)inst->data + !gs_dbuff_index * stride);
    off = (bone + 1) * 0x140;
    flags = (MdlBoneFlags *)(cur_frame + off + 0x1F8);
    if (!flags->detached) {
        actor->detached_parts[actor->detached_count] = idx;
        actor->detached_count++;
        other_bone = other_frame + off;
        parent_ref = &((MdlBone *)(cur_frame + 0x200))[bone].parent;
        parent = *parent_ref;
        flags->detached = 1;
        parent_mtx = other_frame + parent * 0x140 + 0xC0;
        ((MdlBoneFlags *)(other_bone + 0x1F8))->detached = 1;
        sceVu0CopyMatrix(&mtx, parent_mtx);
        sceVu0CopyVector(&part->detach_pos, &mtx.m[3]);
        sceVu0CopyVector(&part->unk_B0, &part->detach_pos);
        part->detach_scale.x = sqrtf(sceVu0InnerProduct(&mtx.m[0], &mtx.m[0]));
        row1 = &mtx.m[1];
        part->detach_scale.y = sqrtf(sceVu0InnerProduct(row1, row1));
        row2 = &mtx.m[2];
        part->detach_scale.z = sqrtf(sceVu0InnerProduct(row2, row2));
        sceVu0CopyVector(&part->detach_velocity, &vec_zero);
        sceVu0Normalize(&part->detach_rot.m[0], &mtx.m[0]);
        sceVu0Normalize(&part->detach_rot.m[1], row1);
        sceVu0Normalize(&part->detach_rot.m[2], row2);
        sceVu0CopyVector(&part->detach_rot.m[3], &vec_origin);
        sceVu0CopyVector(&part->unk_120, &vec_zero);
        sceVu0CopyVector(&part->detach_spin, &vec_origin);
        sceVu0CopyMatrix((Mtx *)((s32)cur_frame + off + 0x100), &mtx);
        sceVu0CopyMatrix((Mtx *)(other_bone + 0x100), &mtx);
        sceVu0CopyVector(&velocity, (Vec *)(cur_frame + *parent_ref * 0x140 + 0xE0));
        sceVu0Normalize(&velocity, &velocity);
        sceVu0ScaleVector(&velocity, &velocity, 250.0f);
        velocity.y += -350.0f;
        sceVu0CopyVector(&part->detach_velocity, &velocity);
        sceVu0ScaleVector(&spin_axis, &axis_x, 0.0625f * (f32)(rand() % 256 - 128));
        sceVu0ScaleVector(&rand_y, &axis_y, 0.0078125f * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&spin_axis, &rand_y, &spin_axis);
        sceVu0ScaleVector(&rand_z, &axis_z, 0.0078125f * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&spin_axis, &rand_z, &spin_axis);
        sceVu0Normalize(&spin_axis, &spin_axis);
        Quat_FromAxisAngle(&part->detach_spin, &spin_axis, 0.09424778f);
        sceVu0ScaleVector(&part->unk_120, &axis_z, 50.0f);
        sceVu0ScaleVector(&drift, &axis_y, -30.0f);
        sceVu0AddVector(&part->unk_120, &drift, &part->unk_120);
    }
}

void Enemy_HidePart(Actor *actor, u8 idx) {
    MdlInst *inst;
    s32 off;
    u8 *data;

    inst = *actor->body->inst;
    data = inst->data;
    off = (actor->part_defs[idx]->bone + 1) * 0x140;
    ((Flags8 *)(data + off))[0x1F8].f.b4 = 1;
    ((Flags8 *)(data + (inst->bone_count * 0x140 + 0x200) + off))[0x1F8].f.b4 = 1;
}
