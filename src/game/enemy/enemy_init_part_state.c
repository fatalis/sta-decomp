#include "common.h"

typedef struct {
    u8 pad00[6];
    u16 partCount;
    u8 pad08[0x38];
    u8 data[];
} EnemyPartModel;

typedef struct {
    u8 pad00[0xB0];
    EnemyPartModel **model;
} EnemyPartState;

typedef struct {
    u8 pad00[0x2A];
    u8 modelIndex;
} EnemyPart;

typedef struct {
    u8 pad00[0x80];
    u8 activeCount;
    u8 pad81[0x433];
    EnemyPart *parts[25];
    EnemyPartState *state;
    u8 pad51C[4];
    u8 activeParts[];
} EnemyPartActor;

typedef struct {
    u8 padBits : 6;
    u8 active : 1;
    u8 lastBit : 1;
} PartFlags;

extern s32 gSfxAllSbss_00201F2C;

enum { PART_STRIDE = 0x140, BANK_HEADER_SIZE = 0x200, PART_FLAGS_OFFSET = 0x1F8 };

static inline s32 bankSize(EnemyPartModel *model) {
    return model->partCount * PART_STRIDE + BANK_HEADER_SIZE;
}

static inline PartFlags *partFlags(u8 *bank, s32 index) {
    return (PartFlags *)(bank + index * PART_STRIDE + PART_FLAGS_OFFSET);
}

void Enemy_InitPartState_1_001A8510(EnemyPartActor *actor, u8 index) {
    s32 currentIndex;
    u8 *currentData;
    s32 currentOffset;
    u8 *otherData;
    s32 otherIndex;
    u8 *otherBase;
    u8 count;

    currentIndex = actor->parts[index]->modelIndex + 1;
    currentData = (*actor->state->model)->data;
    currentOffset = gSfxAllSbss_00201F2C * bankSize(*actor->state->model);

    otherData = (*actor->state->model)->data;
    otherIndex = actor->parts[index]->modelIndex + 1;
    otherBase = otherData + !gSfxAllSbss_00201F2C * bankSize(*actor->state->model);

    if (partFlags(currentData + currentOffset, currentIndex)->active ||
        partFlags(otherBase, otherIndex)->active) {
        u8 i;

        partFlags(currentData + currentOffset, currentIndex)->active = 0;
        partFlags(otherBase, otherIndex)->active = 0;
        count = actor->activeCount;
        for (i = 0; i < count; i++) {
            if (actor->activeParts[i] == index) {
                for (; i < actor->activeCount - 1; i++) {
                    actor->activeParts[i] = actor->activeParts[i + 1];
                }
                actor->activeCount--;
                return;
            }
        }
    }
}
