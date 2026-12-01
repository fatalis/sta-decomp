#include "common.h"

/* rodata_001FCD00: the game's data at 0x001FCD00..., one object per label. */
/* used by: font_load, menu_draw, menu_proc, save_menu_slot, ui_gauge */

const char str_savedata_d_001FCD00[0x10] = "SAVEDATA %d\000\000\000\000\000";
const char str_hp4d4d_001FCD10[0x10] = "HP %4d/%4d\000\000\000\000\000\000";
const char str_mp4d4d_001FCD20[0x10] = "MP %4d/%4d\000\000\000\000\000\000";
const char save_menu_slot_rodata_001FCD30[0x10] = "LOCATION";
const char str_time2d2d2d_001FCD40[0x18] = "TIME %2d:%2d:%2d\000\000\000\000\000\000\000\000";
const char str_empty_001FCD58[0x8] = " EMPTY \000";
const char save_menu_slot_rodata_001FCD60[0x10] = "----";
