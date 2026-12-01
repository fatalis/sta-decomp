#include "game/math.h"
#include "game/core.h"
#include "game/ui.h"
#include "game/player.h"

/* data_001F2790: the game's data at 0x001F2790..., one object per label. */
/* used by: ending_draw, item_menu_draw, map_sheet, menu, ui_draw_elem,
   ui_gauge */

Mtx2 ui_draw_elem_data_001F2790 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
