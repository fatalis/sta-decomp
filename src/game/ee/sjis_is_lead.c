#include "common.h"

s32 Sjis_IsLead(u8 c) {
    s32 result = 0;

    if ((u8)(c + 0x7F) < 0x1F || (u8)(c + 0x20) < 0xB) {
        result = 1;
    }
    return result;
}
