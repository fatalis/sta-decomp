#include "game/ee.h"

void GsText_SetQueue(s32 base, s32 bytes) {
    gs_text->queue_base = base;
    gs_text->queue_bytes = bytes;
}
