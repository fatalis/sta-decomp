#include "common.h"

/* rodata_001FD3F8: the game's data at 0x001FD3F8..., one object per label. */
/* used by: databook, databook_char_list, databook_char_update_wrap,
   databook_item_draw, databook_item_reset, hud_draw */

const s16 hud_draw_rodata_001FD3F8[0x5] = { 2, 3, 6, 5, 4 };
const u16 hud_draw_rodata_001FD402[0x1] __attribute__((aligned(2))) = { 1 };
const u16 hud_draw_rodata_001FD404[0x2] = { 0, 0 };
const char hud_draw_rodata_001FD408[0x8] = "HP";
const char hud_draw_rodata_001FD410[0x8] = "%4d/";
const char hud_draw_rodata_001FD418[0x8] = "%d";
const char hud_draw_rodata_001FD420[0x10] = "MP";
