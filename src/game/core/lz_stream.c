#include "m2c.h"
#include "game/core.h"

s32 Lz_StreamStep(LzStream *c, s32 n) {
    u8 type;
    u32 pos;
    u32 len;
    u32 step;
    u32 rem;
    u32 total;

    type = c->entry->tag[3] - '0';
    if (n != 0) {
        n++;
    }
    while ((total = c->total, pos = c->pos, pos < total) && --n != 0) {
        switch (type) {
        case 0:
            len = 0x4000;
            step = len;
            break;
        case 1:
            rem = total - pos;
            len = c->src->size;
            step = c->src->packed_size;
            if (rem < len) {
                len = rem;
            }
            Lz_DecompressB(c->dst, (u8 *)c->src, step, len);
            break;
        case 2:
            rem = total - pos;
            len = c->src->size;
            step = c->src->packed_size;
            if (rem < len) {
                len = rem;
            }
            Lz_Decompress(c->dst, (u8 *)c->src, step, len);
            break;
        default:
            len = 0;
            step = 0;
            break;
        }
        c->dst += len;
        c->src = (LzChunk *)((u8 *)c->src + step);
        c->pos += len;
    }
    if (pos < total) {
        return 1;
    }
    return 0;
}

s32 Lz_StreamInit(LzStream *a, u8 *b, u8 *c) {
    ArcEntry *s = a->entry;
    s32 e, d, f;

    if (s == 0) {
        return 0;
    }
    e = s->buf_size;
    d = s->packed_size;
    f = s->size;
    if ((u8)(s->tag[3] - '0')) {
        if (c == b) {
            c += (e - (d + 1)) & ~0xF;
        }
    } else {
        return 0;
    }
    a->dst = b;
    a->src = (LzChunk *)c;
    a->total = f;
    a->pos = 0;
    return 1;
}

static inline s32 inner(ArcEntry *h) {
    s32 c = h->buf_size;
    s32 b = h->packed_size;

    if ((u8)(h->tag[3] - '0')) {
        return (c - (b + 1)) & ~0xF;
    }
    return 0;
}

s32 Lz_StreamDone(LzStream *p) {
    ArcEntry *h;

    if (p == NULL) {
        return 0;
    }
    h = p->entry;
    if (h == NULL) {
        return 0;
    }
    return inner(h);
}
