#include "game/core.h"

s32 Lz_StreamStep(LzStream *stream, s32 steps) {
    u8 compression;
    u32 pos;
    u32 len;
    u32 packed_len;
    u32 left;
    u32 total;

    compression = stream->entry->tag[3] - '0';
    if (steps != 0) {
        steps++;
    }
    while ((total = stream->total, pos = stream->pos, pos < total) && --steps != 0) {
        switch (compression) {
        case 0:
            len = 0x4000;
            packed_len = len;
            break;
        case 1:
            left = total - pos;
            len = stream->src->size;
            packed_len = stream->src->packed_size;
            if (left < len) {
                len = left;
            }
            Lz_DecompressB(stream->dst, (u8 *)stream->src, packed_len, len);
            break;
        case 2:
            left = total - pos;
            len = stream->src->size;
            packed_len = stream->src->packed_size;
            if (left < len) {
                len = left;
            }
            Lz_Decompress(stream->dst, (u8 *)stream->src, packed_len, len);
            break;
        default:
            len = 0;
            packed_len = 0;
            break;
        }
        stream->dst += len;
        stream->src = (LzChunk *)((u8 *)stream->src + packed_len);
        stream->pos += len;
    }
    if (pos < total) {
        return 1;
    }
    return 0;
}

s32 Lz_StreamInit(LzStream *stream, u8 *dst, u8 *src) {
    ArcEntry *entry = stream->entry;
    s32 buf_size, packed_size, size;

    if (entry == 0) {
        return 0;
    }
    buf_size = entry->buf_size;
    packed_size = entry->packed_size;
    size = entry->size;
    if ((u8)(entry->tag[3] - '0')) {
        if (src == dst) {
            src += (buf_size - (packed_size + 1)) & ~0xF;
        }
    } else {
        return 0;
    }
    stream->dst = dst;
    stream->src = (LzChunk *)src;
    stream->total = size;
    stream->pos = 0;
    return 1;
}

static inline s32 Lz_PackedOffsetInline(ArcEntry *entry) {
    s32 buf_size = entry->buf_size;
    s32 packed_size = entry->packed_size;

    if ((u8)(entry->tag[3] - '0')) {
        return (buf_size - (packed_size + 1)) & ~0xF;
    }
    return 0;
}

s32 Lz_GetPackedOffset(LzStream *stream) {
    ArcEntry *entry;

    if (stream == NULL) {
        return 0;
    }
    entry = stream->entry;
    if (entry == NULL) {
        return 0;
    }
    return Lz_PackedOffsetInline(entry);
}
