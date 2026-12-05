#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

/* memcpy on the PS2, as retail calls it for these overlapping shifts (forward copies); memmove
   elsewhere, where memcpy on overlapping ranges is undefined. */
#define POOL_SHIFT(dst, src, n) (PLATFORM_PS2 ? memcpy(dst, src, n) : memmove(dst, src, n))

static inline void Pool_ArrayRemoveInline(sptr list_addr, u8 *elem) {
    MemPoolBlock *list = (MemPoolBlock *)list_addr;
    s32 bytes;
    s32 esz;
    s32 off;
    s32 after;
    u8 *base;

    esz = list->list.elem_size;
    base = list->addr;
    after = list->list.count;
    off = elem - base;
    after = after - off / esz - 1;
    if (after != 0) {
        if ((((sptr)base | esz) & 0xF) == 0) {
            bytes = esz * after;
            if (bytes > 0x1400) {
                FlushCache(0);
                Dma_SprCopy(list->addr + off, list->addr + off + esz, bytes / 16);
            } else {
                POOL_SHIFT(base + off, base + off + esz, bytes);
            }
        } else {
            POOL_SHIFT(base + off, base + off + esz, after * esz);
        }
    }

    list->list.count--;
}

static inline void Pool_RingRemoveInline(sptr list_addr, MemPoolBlock *elem) {
    MemPoolBlock *list = (MemPoolBlock *)list_addr;

    if (list->list.prev == elem) {
        list->list.prev = elem->list.next;
    }

    elem->list.next->list.prev = elem->list.prev;
    elem->list.prev->list.next = elem->list.next;
    Pool_Free(list->list.pool, elem);
    list->list.count--;
}

void Pool_ListRemove(MemPoolBlock *list, void *elem) {
    switch (list->list.kind) {
    case POOL_LIST_ARRAY:
        Pool_ArrayRemoveInline((sptr)list, elem);
        break;
    case POOL_LIST_RING:
        Pool_RingRemoveInline((sptr)list, elem);
        break;
    }
}

static void Pool_ListInsertAfter(MemPoolBlock *list, MemPoolBlock *after, MemPoolBlock *elem) {
    u32 esz;
    s32 off;
    MemPool *pool;
    s32 size;
    u32 capacity;
    s32 usable;
    s32 moved;
    u8 *base;

    switch (list->list.kind) {
    case POOL_LIST_ARRAY:
        esz = list->list.elem_size;
        pool = list->list.pool;
        off = (u8 *)after - list->addr;
        capacity = list->size / esz;
        if (capacity == list->list.count) {
            capacity *= 2;
            size = capacity * esz;
            usable = Pool_GetBlockUsable(pool);
            if (usable < size) {
                size = usable;
                if (usable < (s32)(list->size + list->list.elem_size)) {
                    goto skip;
                }
            }

            Pool_Realloc(pool, list, size);
        }

skip:
        moved = list->list.count - off / (s32)esz;
        /* The tail moves up one element, so the ranges overlap once two or more move. The EE's
           memcpy copies forward and would repeat the first moved element over the rest, and
           Dma_SprCopy goes wrong past its first 0x3000-byte chunk: a retail bug if this path ever
           moves two or more. */
        if (moved != 0) {
            base = list->addr;
            if (!(((sptr)base | esz) & 0xF)) {
                size = esz * moved;
                if (size > 5120) {
                    FlushCache(0);
                    Dma_SprCopy(list->addr + off + esz, list->addr + off, size / 16);
                } else {
                    POOL_SHIFT(base + off + esz, base + off, size);
                }
            } else {
                POOL_SHIFT(base + off + esz, base + off, moved * esz);
            }
        }

        memcpy(list->addr + off, elem, esz);
        list->list.count++;
        break;
    case POOL_LIST_RING:
        elem->list.kind = POOL_LIST_RING;
        elem->list.next = after->list.next;
        elem->list.prev = after;
        if (after->list.next == list) {
            list->list.prev = elem;
        } else {
            after->list.next->list.prev = elem;
        }

        after->list.next = elem;
        list->list.count++;
        break;
    }
}

void Pool_ListAppend(MemPoolBlock *list, void *elem) {
    u32 esz;
    MemPool *pool;
    s32 size;
    u32 capacity;
    s32 usable;

    switch (list->list.kind) {
    case POOL_LIST_ARRAY:
        esz = list->list.elem_size;
        pool = list->list.pool;
        capacity = list->size / esz;
        if (capacity == list->list.count) {
            capacity *= 2;
            size = capacity * esz;
            usable = Pool_GetBlockUsable(pool);
            if (usable < size) {
                size = usable;
                if (usable < (s32)(list->size + list->list.elem_size)) {
                    goto skip;
                }
            }

            Pool_Realloc(pool, list, size);
        }

skip:
        memcpy(list->addr + list->list.count * list->list.elem_size, elem, list->list.elem_size);
        list->list.count++;
        break;
    case POOL_LIST_RING:
        Pool_ListInsertAfter(list, list, elem);
        break;
    }
}

void Pool_InitList(MemPool *pool, MemPoolBlock *list) {
    list->list.kind = POOL_LIST_RING;
    list->list.count = 0;
    list->list.next = list;
    list->list.prev = list;
    list->list.pool = pool;
}
