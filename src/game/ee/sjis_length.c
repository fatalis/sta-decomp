#include "game/ee.h"

static inline s32 Sjis_IsLeadInline(u8 c) {
    return (u8)(c + 0x7F) < 0x1F || (u8)(c + 0x20) < 0xB;
}

s32 Sjis_Length(u8 *s, s32 max_len) {
    u8 *limit = (u8 *)-1;
    u8 *end;
    s32 count = 0;
    u16 code;

    if (max_len != -1) {
        limit = s + max_len;
    }
    end = limit - 1;
    for (;;) {
        if (!(s < end || (end == s && !Sjis_IsLeadInline(*s)))) {
            return count;
        }
        s = Sjis_DecodeChar(&code, s);
        if (s == 0) {
            return count;
        }
        if (code != 0xFFFF) {
            count++;
        }
    }
}
