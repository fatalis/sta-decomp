#include "game/math.h"
#include "game/core.h"
#include "game/ui.h"
#include "game/player.h"

/* data_001F2790: the game's data at 0x001F2790..., one object per label. */
/* used by: ending_draw, item_menu_draw, map_sheet, menu, ui_draw_elem,
   ui_gauge */

Mtx2 ui_draw_elem_data_001F2790 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
f32 menu_data_001F27B0[0x4] = { 0.0f, 0.0f, 640.0f, 448.0f };
f32 menu_data_001F27C0[0x4] = { 0.0f, 0.0f, 256.0f, 256.0f };

MenuHandler menu_update_handlers_001F27D0[44] = { MenuProc_CheckReady, Title_LoadGame, 0,
    Title_UpdateWrap, Title_ResetOnEvent, Credits_Update, TitleMenu_Update, Title_StartNewGame, 0,
    SaveMenu_Open, LoadMenu_Open, SaveMenu_HandleEvent, LoadMenu_HandleEvent, Option_Update, 0, 0,
    0, MapSheet_Update, Hud_Update, Pause_HandleEvent, PauseMenu_Open, ItemMenu_Open, Equip_Open, 0,
    Databook_UpdateWrap, DbMap_UpdateWrap, DbChar_UpdateWrap, DbItem_Open, 0, 0, 0, Storage_Open, 0,
    0, Shop_Open, 0, Ending_Update, Ending_HandleEvent, 0, Loading_Nop, GameOver_Update,
    Ending_OpenLoadMenu, 0, 0 };

MenuHandler menu_draw_handlers_001F2880[44] = { MenuProc_DrawList, Title_Nop, 0, Title_DrawLogo,
    Title_PlayOpening, Credits_DrawFrame, Title_Draw, Title_PlayPrologue, 0, SaveMenu_DrawFrame,
    LoadMenu_DrawFrame, MenuProc_DrawItemList, LoadMenu_DrawList, Hud_Draw, 0, 0, 0, MapSheet_Draw,
    Hud_DrawMain, Pause_DrawText, Status_Draw, ItemMenu_Draw, Equip_Draw, 0, Databook_Draw,
    DbMap_Draw, DbChar_Draw, DbItem_Draw, 0, 0, 0, Storage_Draw, 0, 0, Shop_Draw, 0,
    Ending_DrawText, Ending_Draw, 0, Loading_DrawFrame, GameOver_DrawFrame, Ending_PlayMovie, 0,
    0 };
