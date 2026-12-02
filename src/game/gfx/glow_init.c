#include "game/gfx.h"
#include "game/gfx_types.h"
#include "game/mdl.h"

void Glow_Init(void) {
    s32 i;

    glow_init_bss_0030D180.count = 0;
    glow_init_bss_0030D180.free_count = 0x100;
    for (i = 7; i >= 0; i--) {
        glow_init_bss_0030D180.lists[i].n = 0;
    }
    for (i = 0; i < 0x100; i++) {
        glow_init_bss_0030D180.free[0xFF - i] = i;
    }
}

Glow glows_0030D9A0[0x100];
GlowPool glow_init_bss_0030D180;
