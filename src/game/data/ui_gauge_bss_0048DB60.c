#include "common.h"

/* bss_0048DB60: the game's .bss from 0x0048DB60, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: font_load, menu, menu_draw, ui_gauge */

u8 gEquipDrawBss_00496B60[0x1000];
u8 gEquipDrawBss_00495B60[0x1000];
u8 gMenuDrawBss_0048DB60[0x8000] __attribute__((aligned(16)));
