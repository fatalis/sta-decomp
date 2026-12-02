#include "game/enemy.h"
#include "sdk/string.h"
#include "game/core.h"

extern MemPool *enemy_list_sbss_00202278;

static inline s32 registerEnemyData(Actor ***handle) {
    Actor *data;
    u16 slot;

    if (!handle) {
        return 0;
    }
    data = **handle;
    memset(data, 0, sizeof(Actor));
    slot = enemy_list_bss_004A4570.free_slots[--enemy_list_bss_004A4570.free_count];
    data->slot = slot;
    enemy_list_bss_004A4570.handles[slot] = *handle;
    return 1;
}

Actor **EnemyData_Alloc(u16 id) {
    Actor **handle = Pool_Alloc(enemy_list_sbss_00202278, sizeof(Actor));

    if (!registerEnemyData(&handle)) {
        return NULL;
    }
    (*handle)->id = id;
    EnemyMgr_ReleaseData(handle);
    return handle;
}
