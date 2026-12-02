#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/core.h"
#include "game/enemy.h"

const char enemy_stm_path_fmt[0x11] = "chr/c%4.04dm.stm\000";

void EnemyData_GetFile(s32 id, char *out_path, s32 *out_size) {
    char buf[0x100];
    FileHandle *file;

    sprintf(buf, enemy_stm_path_fmt, id);
    if (out_path) {
        strcpy(out_path, buf);
    }

    if (out_size) {
        file = Arc_FindByHash(File_HashName(buf));
        *out_size = File_GetBufSize(file);
        File_Close(file);
    }
}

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
