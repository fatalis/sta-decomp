#include "game/gfx.h"
#include "game/gfx_types.h"
#include "game/mdl.h"

void Glow_Init(void) {
    s32 i;

    glow_pool.count = 0;
    glow_pool.free_count = 0x100;
    for (i = 7; i >= 0; i--) {
        glow_pool.lists[i].n = 0;
    }
    for (i = 0; i < 0x100; i++) {
        glow_pool.free[0xFF - i] = i;
    }
}

Glow glows[0x100];
GlowPool glow_pool;
