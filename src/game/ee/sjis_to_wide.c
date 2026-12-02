#include "game/ee.h"

static inline s32 Sjis_IsLeadInline(u8 c) {
    return (u8)(c + 0x7F) < 0x1F || (u8)(c + 0x20) < 0xB;
}

s32 Sjis_ToWide(u16 *dst, s32 dst_len, const u8 *src, s32 src_len) {
    const u8 *limit;
    const u8 *end;
    s32 count = 0;
    u16 *unused;

    limit = src_len != -1 ? src + src_len : (u8 *)-1;
    for (;;) {
        if (!(count < dst_len)) {
            dst[dst_len - 1] = 0;
            return count;
        }
        end = limit - 1;
        if (src >= end) {
            if (end != src) {
                dst[count] = 0;
                return count;
            }
            if (Sjis_IsLeadInline(*src)) {
                dst[count] = 0;
                return count;
            }
        }
        src = Sjis_DecodeChar(&dst[count], src);
        if (dst[count] != 0xFFFF) {
            count++;
        }
        if (src == 0) {
            return count;
        }
    }
}
