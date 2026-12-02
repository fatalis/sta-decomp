#include "game/mdl.h"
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

static u32 Bits_Read(u32 **src, s32 n);

u8 mdl_create_instance_bss_00486940[0x40];
u8 mdl_create_instance_bss_00486900[0x40];
/* Declared top down: CodeWarrior emits .bss in reverse. */
u16 lz_mtf_table[0x400];
u32 lz_bit_buf;
u8 lz_bits_left;

static inline u32 Lz_ReadLengthInline(u32 **src, u32 base) {
    if (Bits_Read(src, 1) == 0) {
        return base + 1;
    }
    if (Bits_Read(src, 1) == 0) {
        return Bits_Read(src, 1) + base + 2;
    }
    if (Bits_Read(src, 1) == 0) {
        return Bits_Read(src, 3) + base + 4;
    }
    return Bits_Read(src, 5) + base + 12;
}

static inline u32 Lz_ReadBitsInline(u32 **src, s32 n) {
    u32 bits = 0;
    s32 total = n;

    while (n != 0) {
        if (lz_bits_left == 0) {
            lz_bits_left = 32;
            lz_bit_buf = **src;
            (*src)++;
        }
        if (n < lz_bits_left) {
            bits |= (lz_bit_buf & (0xFFFFFFFF >> (32 - n))) << (total - n);
            lz_bits_left -= (u8)n;
            lz_bit_buf >>= n;
            break;
        }
        bits |= (lz_bit_buf & (0xFFFFFFFF >> (32 - lz_bits_left))) << (total - n);
        n -= lz_bits_left;
        lz_bits_left = 0;
    }
    return bits;
}

static inline void Lz_MoveToFrontInline(u32 idx) {
    u16 half;
    u32 dist;

    half = idx >> 1;
    dist = lz_mtf_table[idx];
    for (; idx != half; idx--) {
        lz_mtf_table[idx] = lz_mtf_table[idx - 1];
    }
    lz_mtf_table[half] = dist;
}

s32 Lz_Decompress(u8 *out, u8 *hdr, s32 packed_size, u32 size) {
    u32 idx;
    u16 lit_offset;
    u8 *literals;
    u8 *dst;
    u32 count;
    u32 len;
    u32 *src;
    u16 flag;
    u32 i;
    u32 copy_len;
    u16 unused;

    dst = out;
    lit_offset = *(u16 *)(hdr + 4);
    src = (u32 *)(hdr + 8);
    count = 0;
    literals = (u8 *)src + lit_offset;
    lz_bits_left = 0;
    lz_bit_buf = 0;
    for (i = 0; i < 0x400; i++) {
        lz_mtf_table[i] = i + 1;
    }
    while (count < size) {
        flag = Lz_ReadBitsInline(&src, 1);
        if (flag != 0) {
            if (Lz_ReadBitsInline(&src, 1) == 0) {
                idx = 0;
                len = Lz_ReadLengthInline(&src, 0);
            } else if (Lz_ReadBitsInline(&src, 1) == 0) {
                idx = Lz_ReadBitsInline(&src, 3) + 1;
                len = Lz_ReadLengthInline(&src, 0);
            } else {
                idx = Lz_ReadBitsInline(&src, 10) + 9;
                len = Lz_ReadLengthInline(&src, 1);
            }
            copy_len = len;
            while (len--) {
                *dst = dst[-lz_mtf_table[idx]];
                dst++;
                count++;
            }
            if (idx != 0 && copy_len >= 2) {
                Lz_MoveToFrontInline(idx);
            }
        } else {
            *dst++ = *literals++;
            count++;
        }
    }
    return 1;
}

static u32 Bits_Read(u32 **src, s32 n) {
    u32 bits = 0;
    s32 total = n;
    u8 left;

    while (n != 0) {
        if (lz_bits_left == 0) {
            lz_bits_left = 32;
            lz_bit_buf = **src;
            (*src)++;
        }
        left = lz_bits_left;
        if (n < left) {
            bits |= (lz_bit_buf & (0xFFFFFFFF >> (32 - n))) << (total - n);
            lz_bits_left = left - (u8)n;
            lz_bit_buf >>= n;
            return bits;
        }
        bits |= (lz_bit_buf & (0xFFFFFFFF >> (32 - left))) << (total - n);
        lz_bits_left = 0;
        n -= left;
    }
    return bits;
}

s32 Lz_DecompressB(u8 *out, u8 *hdr, s32 packed_size, u32 size) {
    u32 *src;
    u8 *literals;
    u8 *dst;
    u32 count;
    s32 distance;
    s32 len;
    u16 lit_offset;

    dst = out;
    count = 0;
    lit_offset = *(u16 *)(hdr + 4);
    src = (u32 *)(hdr + 8);
    literals = (u8 *)src + lit_offset;
    lz_bits_left = 0;
    lz_bit_buf = 0;
    while (count < size) {
        if ((u16)Lz_ReadBitsInline(&src, 1) != 0) {
            if (Lz_ReadBitsInline(&src, 1) == 0) {
                distance = 0;
                len = Lz_ReadLengthInline(&src, 0);
            } else if (Lz_ReadBitsInline(&src, 1) == 0) {
                distance = Lz_ReadBitsInline(&src, 3) + 1;
                len = Lz_ReadLengthInline(&src, 0);
            } else {
                distance = Lz_ReadBitsInline(&src, 10) + 9;
                len = Lz_ReadLengthInline(&src, 1);
            }
            distance++;
            while (len--) {
                *dst = dst[-distance];
                count++;
                dst++;
            }
        } else {
            *dst++ = *literals++;
            count++;
        }
    }
    return 1;
}
