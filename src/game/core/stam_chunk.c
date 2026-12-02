#include "game/core.h"

StamChunk *Stam_FindChunk(StamChunk *chunk, s32 tag) {
    u32 j;
    StamChunk *child;
    StamChunk *cur;
    u32 i;
    u16 count;

    child = (StamChunk *)((s8 *)chunk + chunk->child_offset);
    cur = child;
    if (chunk->tag == tag) {
        return chunk;
    }

    if (chunk->tag == tag) {
        return chunk;
    }

    count = chunk->child_count;
    for (i = 0; i < count; i++) {
        if (cur->tag == tag) {
            return cur;
        }

        cur = (StamChunk *)((s8 *)cur + cur->size);
    }

    for (j = 0; j < chunk->child_count; j++) {
        cur = Stam_FindChunk(child, tag);
        if (cur != NULL) {
            return cur;
        }

        child = (StamChunk *)((s8 *)child + child->size);
    }

    return NULL;
}
