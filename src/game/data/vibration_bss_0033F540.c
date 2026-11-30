#include "common.h"

/* bss_0033F6D0: the game's .bss from 0x0033F6D0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: script_op, sfx, sfx_all, sfx_create, sfx_system */

u8 gSfxSystemBss_003407E0[0xec130];
u8 gSfxSystemBss_003406E0[0x100];
u8 gSfxBss_003406D0[0x10];
s32 gSfxAllBss_0033F6D0[0x400] __attribute__((aligned(16)));
