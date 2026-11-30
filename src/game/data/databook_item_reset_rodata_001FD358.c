#include "common.h"

/* rodata_001FD3F8: the game's data at 0x001FD3F8..., one object per label. */
/* used by: databook, databook_char_list, databook_char_update_wrap,
   databook_item_draw, databook_item_reset, hud_draw */
#pragma explicit_zero_data on

const s16 gHudDrawRodata_001FD3F8[0x5] __attribute__((aligned(8))) = { 2, 3, 6, 5, 4 };
const u16 gHudDrawRodata_001FD402[0x1] __attribute__((aligned(2))) = { 1 };
const u16 gHudDrawRodata_001FD404[0x2] = { 0, 0 };
const s8 gHudDrawRodata_001FD408[0x8] = "HP\000\000\000\000\000\000";
const s8 gHudDrawRodata_001FD410[0x8] = { 0x25, 0x34, 0x64, 0x2f, 0, 0, 0, 0 };
const s8 gHudDrawRodata_001FD418[0x8] = { 0x25, 0x64, 0, 0, 0, 0, 0, 0 };
const s8 gHudDrawRodata_001FD420[0xd] = "MP\000\000\000\000\000\000\000\000\000\000\000";
const u8 pad_001FD42D[0x3] __attribute__((aligned(1))) = { 0, 0, 0 };
