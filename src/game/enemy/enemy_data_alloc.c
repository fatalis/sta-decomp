#include "common.h"
#include "actor.h"


extern s32 gEnemyListSbss_00202278;
extern Actor **gEnemyListBss_004A4570[];
extern s16 gEnemyListBss_004A4774[];
extern u16 D_004A4776[];

Actor **Pool_Alloc_3_001288C0(s32 pool, s32 size);
void *memset(void *dest, s32 value, u32 size);
void EnemyMgr_ReleaseData_0_001A51E0(Actor **handle);

static inline s32 registerEnemyData(Actor ***handle) {
    Actor *data;
    u16 slot;

    if (!handle) {
        return 0;
    }
    data = **handle;
    memset(data, 0, sizeof(Actor));
    slot = D_004A4776[--gEnemyListBss_004A4774[0]];
    data->slot = slot;
    gEnemyListBss_004A4570[slot] = *handle;
    return 1;
}

Actor **EnemyData_Alloc_0_001A7D90(s16 id) {
    Actor **handle = Pool_Alloc_3_001288C0(gEnemyListSbss_00202278, sizeof(Actor));

    if (!registerEnemyData(&handle)) {
        return NULL;
    }
    (*handle)->ids = id;
    EnemyMgr_ReleaseData_0_001A51E0(handle);
    return handle;
}
