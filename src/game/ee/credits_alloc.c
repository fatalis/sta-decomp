#include "game/ee.h"

void *Credits_Alloc(s32 size, s32 align) {
    s32 p = credits_load_bss_004BC2F0.heap;

    if (align != 0) {
        p = AlignUpB(p, 0x10);
    }
    credits_load_bss_004BC2F0.heap = p + size;
    return (void *)p;
}
