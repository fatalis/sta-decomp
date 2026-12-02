#include "game/ee.h"

s32 GsText_End(void) {
    s32 *depth = &gs_text->u.h.depth;

    if (*depth == 0) {
        return 0;
    }
    if (--*depth != 0) {
        return 0;
    }
    GsText_Kick();
    if ((gs_text->u.flags & 0x1000000000000ULL) && gs_text->u.h.count != 0) {
        GsText_WaitDma();
    }
    return gs_text->u.h.count;
}
