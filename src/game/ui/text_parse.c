#include "game/ui.h"

static const u16 *Text_ParseColorCode(const u16 *s, u8 *out);

#define STEP_I                               \
    if (*s != '#' || *s == 0)                \
        return s;                            \
    s++;                                     \
    if (*s == '#')                           \
        return s;                            \
    switch (*s) {                            \
    case 'C':                                \
    case 'c':                                \
        s = Text_ParseColorCode(s + 1, out); \
    }

static inline const u16 *Text_ParseEscapeInline(const u16 *s, u8 *out) {
    STEP_I STEP_I STEP_I STEP_I return Text_ParseEscape(s, out);
}

const u16 *Text_ParseEscape(const u16 *s, u8 *out) {
    if (*s != '#' || *s == 0) {
        return s;
    }

    s++;
    if (*s == '#') {
        return s;
    }

    switch (*s) {
    case 'C':
    case 'c':
        s = Text_ParseColorCode(s + 1, out);
    }

    return Text_ParseEscapeInline(s, out);
}

#undef STEP_I

static inline s32 Text_HexDigit(s32 c) {
    if (c >= 0x30 && c < 0x3A) {
        return c - 0x30;
    }

    if (c >= 0x61 && c < 0x67) {
        return c - 0x57;
    }

    if (c >= 0x41 && c < 0x47) {
        return c - 0x37;
    }

    return -1;
}

static const u16 *Text_ParseColorCode(const u16 *s, u8 *out) {
    s32 value;

    value = *s - 0x100;
    if ((u16)value < 0x100) {
        out[3] = value;
        value = *++s - 0x100;
        if ((u16)value > 0xFF) {
            return s;
        }

        out[2] = value;
        value = *++s - 0x100;
        if ((u16)value > 0xFF) {
            return s;
        }

        out[1] = value;
        value = *++s - 0x100;
        if ((u16)value > 0xFF) {
            return s;
        }

        out[0] = value;

        return s + 1;
    }

    value = Text_HexDigit(*s);
    if (value >= 0) {
        u8 digits[8] = { 0 };
        s32 i;
        u8 *digit;

        digits[0] = value;
        s++;
        digit = &digits[1];
        for (i = 1; i < 8; i++) {
            value = Text_HexDigit(*s);
            if (value < 0) {
                return s;
            }

            *digit = value;
            s++;
            digit++;
        }

        out[0] = (digits[0] << 4) | digits[1];
        out[1] = (digits[2] << 4) | digits[3];
        out[2] = (digits[4] << 4) | digits[5];
        out[3] = (digits[6] << 4) | digits[7];
    }

    return s;
}
