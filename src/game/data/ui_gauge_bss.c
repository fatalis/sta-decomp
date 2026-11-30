#include "common.h"

/* bss_0048D170: the game's .bss from 0x0048D170, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: font_load, menu, menu_draw, ui_gauge */

u8 gUiGaugeBss_0048D170[0x1e0] __attribute__((aligned(16)));
