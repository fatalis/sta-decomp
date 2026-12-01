#include "m2c.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

static inline void rm1(s32 qq, u8 *a1) {
    MemPoolBlock *q = (MemPoolBlock *)qq;
    s32 total;
    s32 sz;
    s32 off;
    s32 n;
    u8 *base;

    sz = q->list.elem_size;
    base = q->addr;
    n = q->list.count;
    off = a1 - base;
    n = n - off / sz - 1;
    if (n != 0) {
        if ((((s32)base | sz) & 0xF) == 0) {
            total = sz * n;
            if (total > 0x1400) {
                FlushCache(0);
                Dma_SprCopy(q->addr + off, q->addr + off + sz, total / 16);
            } else {
                memcpy(base + off, base + off + sz, total);
            }
        } else {
            memcpy(base + off, base + off + sz, n * sz);
        }
    }
    q->list.count--;
}

static inline void rm2(s32 qq, MemPoolBlock *a1) {
    MemPoolBlock *q = (MemPoolBlock *)qq;

    if (q->list.prev == a1) {
        q->list.prev = a1->list.next;
    }
    a1->list.next->list.prev = a1->list.prev;
    a1->list.prev->list.next = a1->list.next;
    Pool_Free(q->list.pool, a1);
    q->list.count--;
}

void Pool_ListRemove(MemPoolBlock *list, void *elem) {
    switch (list->list.kind) {
    case 1:
        rm1((s32)list, elem);
        break;
    case 2:
        rm2((s32)list, elem);
        break;
    }
}

void Pool_ListInsertAfter(MemPoolBlock *c, MemPoolBlock *a1, MemPoolBlock *a2) {
    u32 esz;
    s32 off;
    MemPool *h;
    s32 sz;
    u32 n;
    s32 v;
    s32 k;
    u8 *b;

    switch (c->list.kind) {
    case 1:
        esz = c->list.elem_size;
        h = c->list.pool;
        off = (u8 *)a1 - c->addr;
        n = c->size / esz;
        if (n == c->list.count) {
            n *= 2;
            sz = n * esz;
            v = Pool_GetBlockUsable(h);
            if (v < sz) {
                sz = v;
                if (v < (s32)(c->size + c->list.elem_size)) {
                    goto skip;
                }
            }
            Pool_Realloc(h, c, sz);
        }
skip:
        k = c->list.count - off / (s32)esz;
        if (k != 0) {
            b = c->addr;
            if (!(((s32)b | esz) & 0xF)) {
                sz = esz * k;
                if (sz > 0x1400) {
                    FlushCache(0);
                    Dma_SprCopy(c->addr + off + esz, c->addr + off, sz / 16);
                } else {
                    memcpy(b + off + esz, b + off, sz);
                }
            } else {
                memcpy(b + off + esz, b + off, k * esz);
            }
        }
        memcpy(c->addr + off, a2, esz);
        c->list.count++;
        break;
    case 2:
        a2->list.kind = 2;
        a2->list.next = a1->list.next;
        a2->list.prev = a1;
        if (a1->list.next == c) {
            c->list.prev = a2;
        } else {
            a1->list.next->list.prev = a2;
        }
        a1->list.next = a2;
        c->list.count++;
        break;
    }
}

void Pool_ListAppend(MemPoolBlock *c, void *a1) {
    u32 esz;
    MemPool *h;
    s32 sz;
    u32 n;
    s32 v;

    switch (c->list.kind) {
    case 1:
        esz = c->list.elem_size;
        h = c->list.pool;
        n = c->size / esz;
        if (n == c->list.count) {
            n *= 2;
            sz = n * esz;
            v = Pool_GetBlockUsable(h);
            if (v < sz) {
                sz = v;
                if (v < (s32)(c->size + c->list.elem_size)) {
                    goto skip;
                }
            }
            Pool_Realloc(h, c, sz);
        }
skip:
        memcpy(c->addr + c->list.count * c->list.elem_size, a1, c->list.elem_size);
        c->list.count++;
        break;
    case 2:
        Pool_ListInsertAfter(c, c, a1);
        break;
    }
}

void Pool_InitList(MemPool *pool, MemPoolBlock *list) {
    list->list.kind = 2;
    list->list.count = 0;
    list->list.next = list;
    list->list.prev = list;
    list->list.pool = pool;
}
