/* See wip/Enemy_InitPartState_1_001A8510.c for the standalone matching attempt. */
#include "include_asm.h"

#ifdef NONMATCHING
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

void Enemy_InitPartState_1_001A8510(EnemyPartActor *actor, u8 index) {
    s32 currentOffset;
    u8 *otherBase;
    PartFlags *currentFlags;
    s32 otherBank;
    u8 count;
    s32 part;
    u8 *data;
    EnemyPartModel *model;
    u8 *currentBase;
    s32 otherOffset;
    s32 partCount;
    s32 currentBank;
    s32 bankSize;

    part = actor->parts[index]->modelIndex;
    model = *actor->state->model;
    data = model->data;
    partCount = model->partCount;
    currentBank = gSfxAllSbss_00201F2C;
    otherBank = !currentBank;
    bankSize = partCount * 0x140 + 0x200;
    otherOffset = otherBank * bankSize;
    otherBase = data + otherOffset;
    currentOffset = currentBank * bankSize;
    currentBase = data + currentOffset;
    part = (part + 1) * 0x140;
    currentFlags = (PartFlags *)(currentBase + part + 0x1F8);
    if (currentFlags->active || ((PartFlags *)(otherBase + part + 0x1F8))->active) {
        u8 i;
        currentFlags->active = 0;
        ((PartFlags *)(otherBase + part + 0x1F8))->active = 0;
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
#else
INCLUDE_ASM(Enemy_InitPartState_1_001A8510);
#endif
