#include "game/map.h"

#define CHUNK_ID(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define CHUNK_TAG(s) CHUNK_ID((s)[0], (s)[1], (s)[2], (s)[3])

static inline s32 Map_ChunkOffset(StamBlock *data, s32 base) {
    return (s32)Stam_GetData(data) - base;
}

StamChunk *Map_FindChunk(MapObjArea *area, s32 root_in, s32 base) {
    StamChunk *root = (StamChunk *)root_in;
    u32 i;
    u32 j;
    StamChunk *section;
    StamChunk *objects = NULL;

    if (root->tag != CHUNK_ID('S', 'T', 'A', 'M')) {
        return NULL;
    }
    section = (StamChunk *)((u8 *)root + root->child_offset);
    for (i = 0; i < root->child_count;
            section = (StamChunk *)((u8 *)section + section->size), i++) {
        if (section->tag == CHUNK_TAG("STMI")) {
            StamChunk *chunk;

            j = 0;
            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (; j < section->child_count;
                    j++, chunk = (StamChunk *)((u8 *)chunk + chunk->size)) {
                StamBlock *data = &chunk->block;

                switch (chunk->tag) {
                case CHUNK_ID('P', 'A', 'R', 'a'):
                    area->par_offset = Map_ChunkOffset(data, base);
                    area->part_count = data->count;
                    break;
                case CHUNK_ID('O', 'B', 'J', 'a'):
                    area->obj_offset = Map_ChunkOffset(data, base);
                    area->entry_count = data->count;
                    break;
                case CHUNK_ID('C', 'H', 'R', 'a'):
                    area->chr_offset = Map_ChunkOffset(data, base);
                    area->spawn_count = data->count;
                    break;
                case CHUNK_ID('I', 'T', 'E', 'a'):
                    area->ite_offset = Map_ChunkOffset(data, base);
                    area->ite_count = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'D', 'a'):
                    area->ltd_offset = Map_ChunkOffset(data, base);
                    area->ltd_count = data->count;
                    break;
                case CHUNK_ID('F', 'O', 'G', 'a'):
                    area->fog_offset = Map_ChunkOffset(data, base);
                    area->fog_count = data->count;
                    break;
                case CHUNK_ID('E', 'F', 'F', 'a'):
                    area->eff_offset = Map_ChunkOffset(data, base);
                    area->eff_count = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'P', 'a'):
                    area->ltp_offset = Map_ChunkOffset(data, base);
                    area->ltp_count = data->count;
                    break;
                case CHUNK_ID('S', 'E', '_', 'a'):
                    area->se_offset = Map_ChunkOffset(data, base);
                    area->se_count = data->count;
                    break;
                case CHUNK_ID('S', 'F', 'X', 'b'):
                    area->sfx_offset = Map_ChunkOffset(data, base);
                    area->sfx_count = data->count;
                    break;
                case CHUNK_ID('G', 'R', 'P', 'a'):
                    area->grp_offset = Map_ChunkOffset(data, base);
                    break;
                case CHUNK_ID('S', 'C', 'R', 'a'):
                    area->scr_offset = Map_ChunkOffset(data, base);
                    if (data->size == 0) {
                        area->scr_offset = 0;
                    }
                    break;
                case CHUNK_ID('S', 'Y', 'S', 'a'): {
                    MapSys *sys;

                    area->sys_offset = Map_ChunkOffset(data, base);
                    sys = (MapSys *)(base + area->sys_offset);
                    if (sys->fog_scale == 0) {
                        sys->fog_scale = 3000;
                    }
                    break;
                }
                case CHUNK_ID('R', 'O', 'U', 'T'):
                    area->rout_offset = Map_ChunkOffset(data, base);
                    if (data->size == 0) {
                        area->rout_offset = 0;
                    }
                    break;
                }
            }
        }
        if (section->tag == CHUNK_TAG("STEM")) {
            StamChunk *chunk;

            j = 0;
            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (; j < section->child_count;
                    j++, chunk = (StamChunk *)((u8 *)chunk + chunk->size)) {
                StamBlock *data = &chunk->block;

                switch (chunk->tag) {
                case CHUNK_ID('M', 'S', 'G', 'a'):
                    area->msg_offset = Map_ChunkOffset(data, base);
                    break;
                }
            }
        }
        if (section->tag == CHUNK_TAG("STOI")) {
            StamChunk *chunk;

            objects = section;
            j = 0;
            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (; j < section->child_count;
                    j++, chunk = (StamChunk *)((u8 *)chunk + chunk->size)) {
                StamBlock *data = &chunk->block;

                switch (chunk->tag) {
                case CHUNK_ID('O', 'M', 'D', 'a'):
                    area->node_offset = Map_ChunkOffset(data, base);
                    area->animation_count = data->count;
                    break;
                case CHUNK_ID('S', 'T', 'A', 'M'):
                    break;
                }
            }
        }
    }
    return objects;
}
