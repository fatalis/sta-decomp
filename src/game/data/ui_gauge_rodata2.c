#include "common.h"

/* rodata_001FCB80: the game's data at 0x001FCB80..., one object per label. */
/* used by: font_load, menu_draw, menu_proc, save_menu_slot, ui_gauge */
#pragma explicit_zero_data on

const s8 gUiGaugeRodata_001FCB80[0x8] __attribute__((aligned(16))) = "%d\000\000\000\000\000\000";
const s8 gUiGaugeRodata_001FCB88[0x8] = "+%d\000\000\000\000\000";
const s8 gUiGaugeRodata_001FCB90[0x10] = " \000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";
