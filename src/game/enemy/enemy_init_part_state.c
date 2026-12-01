#include "actor.h"

extern s32 sfx_all_sbss_00201F2C;

static inline s32 bankSize(MdlInst *model) {
    return model->bone_count * 0x140 + 0x200;
}

static inline MdlBoneFlags *partFlags(u8 *frame, s32 index) {
    return &((MdlFrame *)frame)->bones[index].flags;
}

void Enemy_InitPartState(Actor *actor, u8 index) {
    s32 currentIndex;
    u8 *currentData;
    s32 currentOffset;
    u8 *otherData;
    s32 otherIndex;
    u8 *otherBase;
    u8 count;

    currentIndex = actor->part_defs[index]->unk_2A + 1;
    currentData = (*actor->body->inst)->data;
    currentOffset = sfx_all_sbss_00201F2C * bankSize(*actor->body->inst);
    otherData = (*actor->body->inst)->data;
    otherIndex = actor->part_defs[index]->unk_2A + 1;
    otherBase = otherData + !sfx_all_sbss_00201F2C * bankSize(*actor->body->inst);
    if (partFlags(currentData + currentOffset, currentIndex)->detached ||
            partFlags(otherBase, otherIndex)->detached) {
        u8 i;

        partFlags(currentData + currentOffset, currentIndex)->detached = 0;
        partFlags(otherBase, otherIndex)->detached = 0;
        count = actor->unk_80;
        for (i = 0; i < count; i++) {
            if (actor->pad_520[i] == index) {
                for (; i < actor->unk_80 - 1; i++) {
                    actor->pad_520[i] = actor->pad_520[i + 1];
                }
                actor->unk_80--;
                return;
            }
        }
    }
}
