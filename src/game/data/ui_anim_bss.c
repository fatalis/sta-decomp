#include "common.h"

/* bss_00486900: the game's .bss from 0x00486900, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: font_draw, ui_anim, ui_draw, ui_gauge */

u8 gMdlCreateInstanceBss_00486940[0x40];
u8 gMdlCreateInstanceBss_00486900[0x40] __attribute__((aligned(16)));
