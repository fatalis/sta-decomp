#include "actor.h"
#include "game/gfx.h"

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
