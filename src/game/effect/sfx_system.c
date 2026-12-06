#include "game/effect.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/string.h"
#include "game/texture.h"

static void Sfx_LoadSystemStam(void);

s8 Sfx_BuildNodeTree(u8 *base, StamChunk *chunk, s8 node, FxNode *nodes) {
    StamChunk *child = (StamChunk *)((s8 *)chunk + chunk->child_offset);
    s32 i;
    s8 child_node;

    if (chunk->tag != sfx_tag_effect && chunk->tag != sfx_tag_emitter) {
        return node;
    }

    if (chunk->child_count != 0) {
        nodes[node].child = node + 1;
    }

    nodes[node].off = (sptr)Stam_GetChunkData(chunk) - (sptr)base;
    node++;
    for (i = 0; i < chunk->child_count; i++) {
        child_node = node;
        node = Sfx_BuildNodeTree(base, child, node, nodes);
        if (i != chunk->child_count - 1) {
            child = (StamChunk *)((s8 *)child + child->size);
            if (child->tag != sfx_tag_emitter) {
                return node;
            }

            nodes[child_node].next = node;
        }
    }

    return node;
}

void Sfx_ClearAll(void) {
    s32 i;
    FxInstance *inst;
    u32 j;

    for (i = 0, inst = sfx_instances; i < FX_INSTANCE_MAX; i++, inst++) {
        if (inst >= sfx_instances && !(&sfx_instances[FX_INSTANCE_MAX - 1] < inst)) {
            Sfx_Free(inst);
            inst->active = 1;
            inst->released = 1;
            inst->stop = 1;
        }
    }

    Sfx_UpdateAll(1.0f);
    Sfx_UpdateAll(1.0f);
    GlowFx_StopAll();
    sceVu0CopyVector(&sfx_world_offset, &vec_zero);
    memset(fx_particles, 0, (size_t)fx_particle_max * sizeof(FxParticle));
    fx_free_count = fx_particle_max;
    for (j = 0; j < fx_particle_max; j++) {
        fx_links[j].prev = j - 1;
        fx_links[j].next = j + 1;
        fx_links[j].sibling = 0xFFFF;
    }

    fx_links[0].prev = 0xFFFF;
    fx_links[fx_particle_max - 1].next = 0xFFFF;
    fx_free_head = 0;
    memset(sfx_instances, 0, sizeof(FxInstance) * FX_INSTANCE_MAX);
}

s32 Sfx_InitSystem(void *mem, s32 size, s32 file_hash) {
    u32 loaded_size;

    Pool_Init(&sfx_pool, mem_regions.base[5], mem_regions.size[5], 0x200);
    if (!Mdl_InitPool(&sfx_mdl_pool, &sfx_pool)) {
        return 0;
    }

    fx_particles = mem;
    fx_particle_max = (u32)size / (sizeof(FxParticle) + 2 * sizeof(FxPrim) + sizeof(FxLink));
    fx_prims = (FxPrim(*)[2])(fx_particles + fx_particle_max);
    fx_links = (FxLink *)(fx_prims + fx_particle_max);
    Noise_InitWrap();
    CosTable_Init();
    Arc_LoadFile(file_hash, &sfx_pool, &sfx_system_file, &loaded_size);
    Sfx_LoadSystemStam();
    GlowFx_Init();
    Sfx_ClearAll();

    return 1;
}

static void Sfx_LoadSystemStam(void) {
    StamChunk *chunk;
    StamChunk *list;
    u32 i;
    u32 j;

    chunk = (StamChunk *)sfx_system_file->addr;
    memset(sfx_system_offsets, 0, sizeof(sfx_system_offsets));
    list = (StamChunk *)((u8 *)chunk + chunk->child_offset);
    for (i = 0; i < chunk->child_count; i++) {
        if (list->tag == sfx_tag_list) {
            break;
        }

        list = (StamChunk *)((u8 *)list + list->size);
    }

    chunk = (StamChunk *)((u8 *)list + list->child_offset);
    for (j = 0; j < list->child_count; j++) {
        if (chunk->tag == sfx_tag_effect) {
            sfx_system_offsets[chunk->block.count] = (u8 *)chunk - sfx_system_file->addr;
        }

        chunk = (StamChunk *)((u8 *)chunk + chunk->size);
    }

    Sfx_LoadStam(sfx_system_file, sfx_system_models, 0x40);
    Tex_RegisterTtix(sfx_system_file);
}

void Fx_FreeParticle(u16 head, u16 id, s32 sorted) {
    u16 *list_head;
    u16 cur;

    list_head = sorted ? &fx_sorted_head : &fx_live_head;
    if (fx_links[id].prev != 0xFFFF) {
        fx_links[fx_links[id].prev].next = fx_links[id].next;
    }

    if (fx_links[id].next != 0xFFFF) {
        fx_links[fx_links[id].next].prev = fx_links[id].prev;
    }

    if (fx_links[id].prev == 0xFFFF) {
        *list_head = fx_links[id].next;
    }

    if (fx_free_head != 0xFFFF) {
        fx_links[fx_free_head].prev = id;
    }

    fx_links[id].next = fx_free_head;
    fx_links[id].prev = 0xFFFF;
    fx_free_head = id;
    fx_free_count++;
    for (cur = head; cur != 0xFFFF; cur = fx_links[cur].sibling) {
        if (id == fx_links[cur].sibling) {
            fx_links[cur].sibling = fx_links[id].sibling;
            break;
        }
    }

    fx_links[id].sibling = 0xFFFF;
    fx_particles[id].active = 0;
    fx_particles[id].dead = 0;
}

u16 Fx_AllocParticle(u16 head, s32 sorted) {
    u16 *list_head;
    u16 id;

    list_head = sorted ? &fx_sorted_head : &fx_live_head;
    if (fx_free_count == 0) {
        return 0xFFFF;
    }

    id = fx_free_head;
    fx_free_head = fx_links[id].next;
    if (fx_free_head != 0xFFFF) {
        fx_links[fx_free_head].prev = 0xFFFF;
    }

    fx_links[id].prev = 0xFFFF;
    fx_links[id].next = *list_head;
    if (*list_head != 0xFFFF) {
        fx_links[*list_head].prev = id;
    }

    *list_head = id;
    fx_free_count--;
    fx_links[id].sibling = head;
    fx_particles[id].active = 1;

    return id;
}

void Sfx_SetDrawLayer(FxInstance *inst, s32 on) {
    inst->header->front_layer = on;
}

u16 Sfx_GetFreeSlots(void) {
    return Pool_GetBlockUsable(&sfx_pool) / 1728;
}

MemPool sfx_pool;
u16 fx_live_head = 0xFFFF;
u16 fx_free_head = 0xFFFF;
u16 fx_sorted_head = 0xFFFF;
s32 sfx_tag_list = TAG_STSI;
s32 sfx_tag_effect = TAG_RTTA;
s32 sfx_tag_emitter = TAG_PTIA;
MemPoolBlock *sfx_system_file;
