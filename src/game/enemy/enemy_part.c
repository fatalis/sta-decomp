#include "game/gfx.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"

static inline s32 Enemy_FrameStrideInline(MdlInst *inst) {
    return MDL_FRAME_SIZE(inst->bone_count);
}

static inline MdlBoneFlags *Enemy_BoneFlagsInline(u8 *frame, s32 idx) {
    return &((MdlFrame *)frame)->bones[idx].flags;
}

void Enemy_ReattachPart(Actor *actor, u8 idx) {
    s32 cur_bone;
    u8 *cur_data;
    s32 cur_offset;
    u8 *other_data;
    s32 other_bone;
    u8 *other_base;
    u8 count;

    cur_bone = actor->part_defs[idx]->bone + 1;
    cur_data = (*actor->body->inst)->data;
    cur_offset = gs_dbuff_index * Enemy_FrameStrideInline(*actor->body->inst);
    other_data = (*actor->body->inst)->data;
    other_bone = actor->part_defs[idx]->bone + 1;
    other_base = other_data + !gs_dbuff_index * Enemy_FrameStrideInline(*actor->body->inst);
    if (Enemy_BoneFlagsInline(cur_data + cur_offset, cur_bone)->detached ||
            Enemy_BoneFlagsInline(other_base, other_bone)->detached) {
        u8 i;

        Enemy_BoneFlagsInline(cur_data + cur_offset, cur_bone)->detached = 0;
        Enemy_BoneFlagsInline(other_base, other_bone)->detached = 0;
        count = actor->detached_count;
        for (i = 0; i < count; i++) {
            if (actor->detached_parts[i] == idx) {
                for (; i < actor->detached_count - 1; i++) {
                    actor->detached_parts[i] = actor->detached_parts[i + 1];
                }

                actor->detached_count--;

                return;
            }
        }
    }
}

void Enemy_ShowPart(Actor *actor, u8 idx) {
    MdlInst *inst;
    s32 off;
    s32 zero;
    u8 *data;

    inst = *actor->body->inst;
    data = inst->data;
    off = (actor->part_defs[idx]->bone + 1) * sizeof(MdlBone);
    zero = 0;
    ((MdlFrame *)(data + off))->bones[0].flags.hide_tree = zero;
    ((MdlFrame *)(data + MDL_FRAME_SIZE(inst->bone_count) + off))->bones[0].flags.hide_tree = zero;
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
    stride = MDL_FRAME_SIZE(inst->bone_count);
    cur_frame = (u8 *)((sptr)inst->data + gs_dbuff_index * stride);
    other_frame = (u8 *)((sptr)inst->data + !gs_dbuff_index * stride);
    off = (bone + 1) * sizeof(MdlBone);
    flags = &((MdlFrame *)(cur_frame + off))->bones[0].flags;
    if (!flags->detached) {
        actor->detached_parts[actor->detached_count] = idx;
        actor->detached_count++;
        other_bone = other_frame + off;
        parent_ref = &((MdlBone *)(cur_frame + sizeof(MdlFrame)))[bone].parent;
        parent = *parent_ref;
        flags->detached = 1;
        parent_mtx = (u8 *)&((MdlFrame *)other_frame)->bones[parent];
        ((MdlFrame *)other_bone)->bones[0].flags.detached = 1;
        sceVu0CopyMatrix(&mtx, (Mtx *)parent_mtx);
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
        sceVu0CopyVector(&part->detach_offset, &vec_zero);
        sceVu0CopyVector(&part->detach_spin, &vec_origin);
        sceVu0CopyMatrix(&((MdlFrame *)((u8 *)cur_frame + off))->bones[0].detached_parent, &mtx);
        sceVu0CopyMatrix(&((MdlFrame *)other_bone)->bones[0].detached_parent, &mtx);
        sceVu0CopyVector(&velocity, &((MdlFrame *)cur_frame)->bones[*parent_ref].m.m[2]);
        sceVu0Normalize(&velocity, &velocity);
        sceVu0ScaleVector(&velocity, &velocity, 250.0f);
        velocity.y += -350.0f;
        sceVu0CopyVector(&part->detach_velocity, &velocity);
        sceVu0ScaleVector(&spin_axis, &axis_x, 0.0625f * (f32)(rand() % 256 - 128));
        sceVu0ScaleVector(&rand_y, &axis_y, FIX7_SCALE * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&spin_axis, &rand_y, &spin_axis);
        sceVu0ScaleVector(&rand_z, &axis_z, FIX7_SCALE * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&spin_axis, &rand_z, &spin_axis);
        sceVu0Normalize(&spin_axis, &spin_axis);
        Quat_FromAxisAngle(&part->detach_spin, &spin_axis, 0.09424778f);
        sceVu0ScaleVector(&part->detach_offset, &axis_z, 50.0f);
        sceVu0ScaleVector(&drift, &axis_y, -30.0f);
        sceVu0AddVector(&part->detach_offset, &drift, &part->detach_offset);
    }
}

void Enemy_HidePart(Actor *actor, u8 idx) {
    MdlInst *inst;
    s32 off;
    u8 *data;

    inst = *actor->body->inst;
    data = inst->data;
    off = (actor->part_defs[idx]->bone + 1) * sizeof(MdlBone);
    ((MdlFrame *)(data + off))->bones[0].flags.hide_tree = 1;
    ((MdlFrame *)(data + MDL_FRAME_SIZE(inst->bone_count) + off))->bones[0].flags.hide_tree = 1;
}
