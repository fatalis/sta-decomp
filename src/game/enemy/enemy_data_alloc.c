#include "game/enemy.h"
#include "sdk/string.h"
#include "game/core.h"

static inline s32 EnemyData_RegisterInline(Actor ***handle) {
    Actor *actor;
    u16 slot;

    if (!handle) {
        return 0;
    }
    actor = **handle;
    memset(actor, 0, sizeof(Actor));
    slot = actor_list.free_slots[--actor_list.free_count];
    actor->slot = slot;
    actor_list.handles[slot] = *handle;
    return 1;
}

Actor **EnemyData_Alloc(u16 id) {
    Actor **handle = Pool_Alloc(enemy_pool, sizeof(Actor));

    if (!EnemyData_RegisterInline(&handle)) {
        return NULL;
    }
    (*handle)->id = id;
    EnemyMgr_RequestData(handle);
    return handle;
}
