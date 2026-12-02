#include "game/ee.h"

s32 GsText_Begin(void) {
    GsTextState *state = gs_text;

    if (state->font == 0) {
        return -1;
    }
    if (++state->u.h.depth != 1) {
        return 0;
    }
    GsText_ResetState();
    gs_text->tag = 0;
    gs_text->u.h.count = 0;
    gs_text->cursor.w = (s32 *)gs_text->packet_base;
    GsText_FlushPacket();
    return 0;
}
