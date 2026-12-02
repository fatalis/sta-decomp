#include "game/gfx.h"
#include "game/mdl.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

MdlInst **Mdl_CreateInstance(MdlPool *mp, MdlRes **res_handle, s32 first_mesh, s32 count) {
    void *entry;
    s32 bone_count;
    MdlInst *inst;
    s32 size;
    MdlInst **handle;
    s32 i;
    s32 j;
    MdlFrame *frame;
    u8 *base;
    MdlRes *res;
    MdlMesh *meshes;
    s32 parent;
    u8 parent_mesh;
    MdlMesh *mesh;

    res = *res_handle;
    bone_count = 0;
    if (first_mesh == -1) {
        first_mesh = 0;
        if (count == -1) {
            bone_count = res->mesh_count;
        }
    }

    if (count != -1) {
        bone_count = count;
    }

    FlushCache(0);
    size = (bone_count * (s32)sizeof(MdlBone) + (s32)sizeof(MdlFrame)) * 2 + sizeof(MdlInst);
    handle = Pool_Alloc(mp->pool, size);
    entry = handle;
    if (handle == NULL) {
        return NULL;
    }

    Pool_ListAppend(&mp->instances, entry);
    memset(*handle, 0, size);
    inst = *handle;
    inst->res = res_handle;
    inst->first_mesh = first_mesh;
    inst->bone_count = bone_count;
    inst->motion_w = 0;
    inst->frame = 0.0f;
    inst->prev_frame = 0.0f;
    inst->speed = 1.0f;
    inst->blend_in = 0.0f;
    inst->blend_out = 0.0f;
    inst->flags = 0;
    inst->b0 = 1;
    inst->visible = 1;
    inst->b2 = 1;
    inst->batch_materials = 1;
    inst->textured = 1;
    inst->skinned = 1;
    inst->hide_frames = 0;
    res->ref_count++;
    if (count == -1) {
        for (i = 0; i < 2; i++) {
            frame = (MdlFrame *)((sptr)inst->data + (u32)i * (bone_count * (s32)sizeof(MdlBone) +
                                                                     (s32)sizeof(MdlFrame)));
            base = res->file->addr;
            meshes = res->meshes;
            sceVu0CopyMatrix(&frame->bones[0].base, &mdl_mtx_identity);
            sceVu0CopyMatrix(&frame->bones[0].m, &mdl_mtx_identity);
            frame->bones[0].index = 0xFF;
            frame->bones[0].coll_mesh = 0xFF;
            frame->bones[0].scale = 1.0f;
            frame->kind = res->kind;
            frame->glow_count = 0;
            for (j = 0; j < bone_count; j++) {
                mesh = &meshes[first_mesh + j];
                if (mesh->world_mtx == 0) {
                    sceVu0CopyMatrix(&frame->bones[j + 1].m, &mdl_mtx_identity);
                    sceVu0CopyMatrix(&frame->bones[j + 1].base, &mdl_mtx_identity);
                } else {
                    sceVu0CopyMatrix(&frame->bones[j + 1].m, (Mtx *)(base + mesh->world_mtx));
                    sceVu0CopyMatrix(&frame->bones[j + 1].base, (Mtx *)(base + mesh->local_mtx));
                }

                parent_mesh = ((MdlMeshHeader *)(base + mesh->geom))->parent;
                parent = 0;
                if (parent_mesh != 0xFF) {
                    parent = parent_mesh - first_mesh + 1;
                    if (parent <= 0) {
                        parent = 0;
                    }
                }

                frame->bones[j + 1].index = j;
                frame->bones[j + 1].coll_mesh = j;
                frame->bones[j + 1].parent = parent;
                frame->bones[j + 1].scale = 1.0f;
            }
        }
    }

    return handle;
}

Mtx mdl_mtx_identity = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } };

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
