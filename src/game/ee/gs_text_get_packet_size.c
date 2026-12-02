#include "common.h"

s32 GsText_GetPacketSize(s32 mode, s32 glyphs) {
    s32 qwords;

    mode &= 0xFF;
    if (glyphs == 0) {
        return 0;
    }
    qwords = mode == -6;
    if (mode != -1) {
        qwords += glyphs * 12;
    } else {
        qwords += glyphs;
    }
    return qwords * 16;
}
