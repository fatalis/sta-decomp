#include "game/core.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

s32 Pool_Compact(MemPool *pool) {
    u32 plan_done;
    MemPoolBlock *block;
    MemPoolBlock *next;
    MemPoolBlock *prev;
    u8 *from, *to;
    u32 size;

    plan_done = pool->plan_done;
    if (pool->compact_locked) {
        return 0;
    }

    if (pool->dead_count == 0) {
        pool->planned = 0;

        return 1;
    }

    prev = NULL;
    for (block = pool->head; block != NULL; block = next) {
        next = block->next;
        if (block->state == 2) {
            if (prev == NULL) {
                pool->head = next;
            } else {
                prev->next = next;
            }

            if (block == pool->tail) {
                pool->tail = prev;
            }

            block->next = pool->dead;
            pool->dead = block;
        } else {
            from = block->addr;
            to = block->dest;
            if (to != from) {
                size = block->size;
                if (size >= 0x1400 && from - to > 0) {
                    FlushCache(0);
                    Dma_SprCopy(block->dest, block->addr, block->size >> 4);
                } else {
                    memcpy(to, from, size);
                }

                block->addr = block->dest;
            }

            prev = block;
        }
    }

    pool->planned = 0;
    pool->plan_done = 0;
    if (plan_done) {
        {
            MemPoolBlock *next_dead, *dead;

            dead = pool->dead;
            if (dead != pool->free_block) {
                do {
                    next_dead = dead->next;
                    pool->free_block->addr -= dead->size;
                    pool->free_block->size += dead->size;
                    dead->addr = 0;
                    dead->dest = 0;
                    dead->size = 0;
                    dead->state = 0;
                    dead->next = pool->free_block->next;
                    pool->free_block->next = dead;
                    pool->free_count++;
                    pool->dead_count--;
                    dead = next_dead;
                } while (next_dead != pool->free_block);
            }
        }
        pool->dead = pool->free_block;
    }

    pool->unk_18_4 = 0;

    return plan_done;
}

void Pool_PlanCompact(MemPool *pool, u32 limit) {
    s32 shift = 0;
    u32 moved = 0;
    MemPoolBlock *block;
    MemPoolBlock *next;

    if (pool->compact_locked == 0) {
        pool->unk_18_4 = 0;
        if (pool->dead_count == 0) {
            pool->planned = 1;

            return;
        }

        for (block = pool->head; block != NULL; block = next) {
            next = block->next;
            if (block->state) {
                shift += block->size;
                block->state = 2;
                continue;
            }

            if (shift == 0) {
                continue;
            }

            block->dest = block->addr - shift;
            moved += block->size;
            if (!(moved < limit)) {
                break;
            }
        }

        if (block == NULL) {
            pool->plan_done = 1;
        }

        pool->planned = 1;
        pool->unk_18_4 = 1;
    }
}

void Pool_Free(MemPool *pool, void *handle) {
    MemPoolBlock *block = handle;

    pool->free += block->size;
    block->state = 1;
    pool->dead_count++;
}

static inline s32 Pool_UsableInline(MemPool *pool) {
    s32 usable;

    if (pool->flags & 1) {
        if (pool->free_count == 1 && pool->dead_count == 0) {
            return 0;
        }

        usable = pool->free - 0x3F;
    } else {
        if (pool->free_count == 1) {
            return 0;
        }

        usable = pool->free_block->size - 0x3F;
    }

    if (usable < 0) {
        usable = 0;
    }

    return usable;
}

s32 Pool_Realloc(MemPool *pool, void *handle, u32 size) {
    MemPoolBlock *block = handle;
    MemPoolBlock *new_block;
    MemPoolBlock *prev;
    MemPoolBlock *cur;
    u32 copy_size;
    u8 *tmp_addr;
    s32 tmp;

    if (Pool_UsableInline(pool) <= size) {
        return 0;
    }

    if (size == block->size) {
        return 1;
    }

    new_block = Pool_Alloc(pool, size);
    copy_size = block->size;
    if (new_block->size < copy_size) {
        copy_size = new_block->size;
    }

    if ((s32)copy_size >= 0x1400) {
        FlushCache(0);
        Dma_SprCopy(new_block->addr, block->addr, (s32)copy_size / 16);
    } else {
        memcpy(new_block->addr, block->addr, copy_size);
    }

    tmp_addr = block->addr;
    block->addr = new_block->addr;
    new_block->addr = tmp_addr;
    tmp_addr = block->dest;
    block->dest = new_block->dest;
    new_block->dest = tmp_addr;
    tmp = block->word_14;
    block->word_14 = new_block->word_14;
    new_block->word_14 = tmp;
    tmp = block->size;
    block->size = new_block->size;
    new_block->size = tmp;
    prev = NULL;
    for (cur = pool->head; cur != NULL; cur = cur->next) {
        if (cur->next == new_block) {
            prev = cur;
            break;
        }
    }

    if (block == pool->head) {
        pool->head = new_block;
    } else {
        for (cur = pool->head; cur != NULL; cur = cur->next) {
            if (cur->next == block) {
                cur->next = new_block;
                break;
            }
        }
    }

    new_block->next = block->next;
    if (new_block->next == new_block) {
        new_block->next = block;
    }

    if (prev != block) {
        prev->next = block;
    }

    block->next = NULL;
    pool->tail = block;
    pool->free += new_block->size;
    new_block->state = 1;
    pool->dead_count++;

    return 1;
}

u32 Pool_GetBlockUsable(MemPool *pool) {
    return Pool_UsableInline(pool);
}

void *Pool_Alloc(MemPool *pool, s32 size) {
    MemPoolBlock *block;

    size = (size + 0x3F) & ~0x3F;
    if (pool->free < size) {
        return NULL;
    }

    if (pool->free_block->size < (u32)size || pool->free_count < 2) {
        if (pool->flags & 1) {
            Pool_PlanCompact(pool, -1);
            Pool_Compact(pool);
        } else {
            return NULL;
        }
    }

    block = pool->free_block->next;
    pool->free -= size;
    pool->free_count--;
    block->addr = pool->free_block->addr;
    pool->free_block->next = block->next;
    pool->free_block->size -= size;
    pool->free_block->addr += size;
    if (pool->head == NULL) {
        pool->head = block;
    }

    if (pool->tail != NULL) {
        pool->tail->next = block;
    }

    pool->tail = block;
    if ((u32)size >= 0x1400) {
        FlushCache(0);
        Dma_SprInit();
        Dma_SprClear(block->addr, size);
    } else {
        memset(block->addr, 0, size);
    }

    block->dest = block->addr;
    block->size = size;
    block->state = 0;
    block->next = NULL;

    return block;
}

void Pool_Init(MemPool *pool, void *area, s32 size, u32 block_count) {
    MemPoolBlock *block = area;
    s32 i;

    pool->blocks = block;
    pool->size = size;
    pool->free = size - block_count * sizeof(MemPoolBlock);
    pool->block_count = block_count;
    pool->free_count = block_count;
    pool->dead_count = 0;
    pool->head = 0;
    pool->tail = 0;
    pool->planned = 0;
    pool->plan_done = 0;
    pool->compactable = 0;
    pool->compact_locked = 0;
    pool->unk_18_4 = 0;
    pool->free_block = block;
    for (i = 0; i < (s32)block_count; i++) {
        block->addr = 0;
        block->dest = 0;
        block->size = 0;
        block->state = 0;
        block->next = block + 1;
        block += 1;
    }

    pool->free_block->addr = (u8 *)(pool->blocks + block_count);
    pool->free_block->dest = pool->free_block->addr;
    pool->free_block->size = pool->free;
    block[-1].next = 0;
    pool->dead = pool->free_block;
}
