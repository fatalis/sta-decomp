#include "common.h"
#include "game/ee.h"

void *GsText_Alloc(s32 size, s32 align) {
    s32 p;

    p = gs_text_heap;
    if ((align << 0x18) != 0) {
        p = AlignUp(p, 0x10U);
    }
    gs_text_heap = p + size;
    return (void *)p;
}
