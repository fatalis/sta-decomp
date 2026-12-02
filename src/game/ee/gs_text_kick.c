#include "game/ee.h"

#define BIT 0x1000000000000ULL

void GsText_Kick(void) {
    s32 unused;

    if (gs_text->packet_base != 0) {
        if (gs_text->u.h.count != 0) {
            gs_text->cursor.w -= 0x34;
            if (!(gs_text->u.flags & BIT)) {
                gs_text->cursor.w -= 4;
            }
            *gs_text->cursor.w = 0xC;
            if (!(gs_text->u.flags & BIT)) {
                (*gs_text->cursor.w)++;
            }
        } else {
            *gs_text->cursor.w = 0;
        }
        if (!(gs_text->u.flags & BIT)) {
            *gs_text->cursor.w |= 0x60000000;
        } else {
            *gs_text->cursor.w |= 0x70000000;
        }
        gs_text->cursor.w[1] = 0;
    }
}
