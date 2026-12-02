#include "game/ee.h"

void GsText_SetVram(s32 arg0, u32 arg1) {
    gs_text->packet_base = AlignUp(arg0, 0x10);
    gs_text->packet_bytes = arg1;
    gs_text->packet_bytes -= gs_text->packet_base - arg0;
    gs_text->capacity = gs_text->packet_bytes >> 4;
    gs_text->capacity -= 6;
    gs_text->capacity /= 13;
}
