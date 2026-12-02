#include "game/ee.h"

void *Credits_Alloc(s32 size, s32 align) {
    s32 ptr = credits_state.heap;

    if (align != 0) {
        ptr = AlignUpB(ptr, 0x10);
    }
    credits_state.heap = ptr + size;
    return (void *)ptr;
}
