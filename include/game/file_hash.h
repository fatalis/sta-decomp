#ifndef GAME_FILE_HASH_H
#define GAME_FILE_HASH_H

/* Archive files loaded by hash (Arc_LoadFile, Arc_FindByHash): File_HashName of the base name.
   Names in quotes hash to the value: five are strings in the retail ELF (title.tdc, shop.tdc,
   option.tdc, se_static.stm, sta_abyss.ico), the rest dictionary words that match all 32 bits. The others are named after what loads them; their file names are unknown. */
#define FILE_TITLE_TDC 0x45E87010 /* "title.tdc" */
#define FILE_FRONTEND_TDC 0xF732041D /* "frontend.tdc" */
#define FILE_MAIN_TDC 0x0EBC6141 /* "main.tdc" */
#define FILE_SHOP_TDC 0x90BC19D0 /* "shop.tdc" */
#define FILE_RES_TDC 0x13BD5472 /* "res.tdc" */
#define FILE_SAVELOAD_TDC 0x017964EB /* "saveload.tdc" */
#define FILE_OPTION_TDC 0x9D2C05C0 /* "option.tdc" */
#define FILE_FONT_TDC 0x84A34CE9 /* "sta_font.tdc": the font's textures */
#define FILE_FONT_GLYPHS 0x84A23D27 /* the font's glyph table */
#define FILE_SE_STATIC 0xE728760E /* "se_static.stm": the always-loaded sound bank */
#define FILE_SAVE_ICON 0x943CDF5F /* "sta_abyss.ico" */
#define FILE_ITEM_TABLE 0x48F91304 /* ITPM, the item base table (Item_LoadTableB) */
#define FILE_ITEM_OVERLAY 0x0DBC359C /* the item overlay records (Item_LoadTables) */
#define FILE_ENEMY_TYPES 0x03F114AF /* the enemy type table, 64 bytes each */
#define FILE_PLAYER_TEX 0x0374169A /* the player's textures (Player_InitActor) */
#define FILE_STAFF_ROLL 0xC6EE908E /* the staff roll (Ending_PlayStaffRoll) */

/* The menu layouts (Menu_LoadLayout), one per .tdc above: "<name>.mnu". Every one of the seven
   names matches, which also confirms the .tdc names. */
#define FILE_RES_MNU 0x13BCC6E4 /* "res.mnu" */
#define FILE_FRONTEND_MNU 0xF733968B /* "frontend.mnu" */
#define FILE_MAIN_MNU 0x0EBDF3D7 /* "main.mnu" */
#define FILE_TITLE_MNU 0x45E9E286 /* "title.mnu" */
#define FILE_SAVELOAD_MNU 0x0178F67D /* "saveload.mnu" */
#define FILE_OPTION_MNU 0x9D2D9756 /* "option.mnu" */
#define FILE_SHOP_MNU 0x90BD8B46 /* "shop.mnu" */

#endif
