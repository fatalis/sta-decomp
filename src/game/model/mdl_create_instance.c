#include "game/mdl.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

MdlInst **Mdl_CreateInstance(MdlPool *pool, MdlRes **sourceHandle, s32 firstNode, s32 count) {
    void *entry;
    s32 nodeCount;
    MdlInst *instance;
    s32 size;
    MdlInst **instanceHandle;
    s32 i;
    s32 j;
    MdlFrame *blk;
    u8 *base;
    MdlRes *src;
    MdlMesh *entries;
    s32 v;
    u8 parentIndex;
    MdlMesh *e;

    src = *sourceHandle;
    nodeCount = 0;
    if (firstNode == -1) {
        firstNode = 0;
        if (count == -1) {
            nodeCount = src->mesh_count;
        }
    }
    if (count != -1) {
        nodeCount = count;
    }
    FlushCache(0);
    size = (nodeCount * 0x140 + 0x200) * 2 + 0x40;
    instanceHandle = Pool_Alloc(pool->pool, size);
    entry = instanceHandle;
    if (instanceHandle == NULL) {
        return NULL;
    }
    Pool_ListAppend(&pool->instances, entry);
    memset(*instanceHandle, 0, size);
    instance = *instanceHandle;
    instance->res = sourceHandle;
    instance->first_mesh = firstNode;
    instance->bone_count = nodeCount;
    instance->motion_w = 0;
    instance->frame = 0.0f;
    instance->prev_frame = 0.0f;
    instance->unk_14 = 1.0f;
    instance->unk_18 = 0.0f;
    instance->unk_1C = 0.0f;
    instance->flags = 0;
    instance->b0 = 1;
    instance->b1 = 1;
    instance->b2 = 1;
    instance->b3 = 1;
    instance->b4 = 1;
    instance->b5 = 1;
    instance->b6 = 0;
    src->ref_count++;
    if (count == -1) {
        for (i = 0; i < 2; i++) {
            blk = (MdlFrame *)((s32)instance->data + (u32)i * (nodeCount * 0x140 + 0x200));
            base = src->file->addr;
            entries = src->meshes;
            sceVu0CopyMatrix(&blk->bones[0].base, &mtx_identity_001F2340);
            sceVu0CopyMatrix(&blk->bones[0].m, &mtx_identity_001F2340);
            blk->bones[0].index = 0xFF;
            blk->bones[0].coll_mesh = 0xFF;
            blk->bones[0].scale = 1.0f;
            blk->kind = src->kind;
            blk->unk_4 = 0;
            for (j = 0; j < nodeCount; j++) {
                e = &entries[firstNode + j];
                if (e->world_mtx == 0) {
                    sceVu0CopyMatrix(&blk->bones[j + 1].m, &mtx_identity_001F2340);
                    sceVu0CopyMatrix(&blk->bones[j + 1].base, &mtx_identity_001F2340);
                } else {
                    sceVu0CopyMatrix(&blk->bones[j + 1].m, (Mtx *)(base + e->world_mtx));
                    sceVu0CopyMatrix(&blk->bones[j + 1].base, (Mtx *)(base + e->local_mtx));
                }
                parentIndex = ((MdlMeshHeader *)(base + e->geom))->parent;
                v = 0;
                if (parentIndex != 0xFF) {
                    v = parentIndex - firstNode + 1;
                    if (v <= 0) {
                        v = 0;
                    }
                }
                blk->bones[j + 1].index = j;
                blk->bones[j + 1].coll_mesh = j;
                blk->bones[j + 1].parent = v;
                blk->bones[j + 1].scale = 1.0f;
            }
        }
    }
    return instanceHandle;
}

Mtx mtx_identity_001F2340 = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } };
