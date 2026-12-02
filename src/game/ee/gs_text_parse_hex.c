#include "game/ee.h"

u16 *GsText_ParseHex(u16 *p, u32 *out) {
    u8 digits[8];
    s32 i, digit;
    u8 byte0, byte1, byte2, byte3;

    if ((u16)(*p - 0x100) < 0x100) {
        byte0 = *p++;
        if ((u16)(*p - 0x100) >= 0x100) {
            return p;
        }
        byte1 = *p++;
        if ((u16)(*p - 0x100) >= 0x100) {
            return p;
        }
        byte2 = *p++;
        if ((u16)(*p - 0x100) >= 0x100) {
            return p;
        }
        byte3 = *p++;
        *out = (byte0 << 24) | (byte1 << 16) | (byte2 << 8) | byte3;
        return p;
    }
    digit = HexDigit(*p);
    if (digit >= 0) {
        digits[0] = digit;
        p++;
        for (i = 1; i < 8; i++) {
            digit = HexDigit(*p);
            if (digit < 0) {
                goto end;
            }
            digits[i] = digit;
            p++;
        }
        *out = (digits[0] << 28) | (digits[1] << 24) | (digits[2] << 20) | (digits[3] << 16) |
               (digits[4] << 12) | (digits[5] << 8) | (digits[6] << 4) | digits[7];
    }
end:
    return p;
}
