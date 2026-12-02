#include "common.h"
#include "game/gfx.h"
#include "game/core.h"
#include "game/model.h"

void Mdl_DestroyInstance(MdlPool *mp, MdlInst **inst) {
    Mdl_Free(mp, (*inst)->res);
    Pool_ListRemove(&mp->instances, inst);
}

s32 Mdl_InitPool(MdlPool *mp, MemPool *pool) {
    if (pool == NULL) {
        return 0;
    }
    if (mp == NULL) {
        return 0;
    }
    mp->pool = pool;
    Pool_InitList(pool, &mp->models);
    Pool_InitList(pool, &mp->instances);
    Gfx_InitGifTagTables();
    return 1;
}
