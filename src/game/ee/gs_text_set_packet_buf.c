#include "game/ee.h"

void GsText_SetPacketBuf(s32 buf, u32 bytes) {
    gs_text->packet_base = AlignUp(buf, 0x10);
    gs_text->packet_bytes = bytes;
    gs_text->packet_bytes -= gs_text->packet_base - buf;
    gs_text->capacity = gs_text->packet_bytes >> 4;
    gs_text->capacity -= 6;
    gs_text->capacity /= 13;
}
