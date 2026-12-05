#ifndef GAME_UI_H
#define GAME_UI_H

#include "common.h"
#include "game/core.h"
#include "game/texture.h"

struct ActorCtl;

void Hud_DrawQuad(s32 x0, s32 y0, s32 x1, s32 y1, u32 color, s32 blend, Texture *tex);

#include "game/gfx_types.h"
#include "game/ui_types.h"

extern TextGlyph text_glyphs[0x400];

MenuLayout *MenuLayout_Get(s32 i);
UiSpriteGroup *MenuLayout_GetGroups(s32 i);
void Ui_DrawElem(UiElem *elem, UiSpriteGroup *group);
void Ui_DrawList(UiElem *elem, UiSpriteGroup *group, UiDrawProc *fn, sptr arg);

/* A character entry of the databook (DbChar_Find): its id, its HP and the two arrays
   DbChar_CalcStatBars copies into the stat ring's bars. */
typedef struct {
    s32 id;
    u16 hp;
    u16 pad_06;
    u16 stats[8];
    u16 damage[6];
    u8 pad_24[0xC];
} DbCharEntry;

/* The header of the menu's table files (the .txm files of menu/, menu/dbchar.sta): count entries follow it. */
typedef struct {
    s32 unk_00;
    u32 count;
    s32 unk_08;
    s32 unk_0C;
} TableHeader;

/* A text table (menu/dbmap.txm, dbchar.txm, dbitem.txm): per id, the offsets from the start of
   the file of its name and of the text the databook shows on the help line. */
typedef struct {
    u32 id;
    s32 name;
    s32 text;
} TextEntry;

typedef struct {
    TableHeader hdr;
    TextEntry entries[1];
} TextTable;

/* The help line texts (menu/help.txm, Msg_GetText). */
typedef struct {
    s32 id;
    s32 text;
} MsgEntry;

typedef struct {
    TableHeader hdr;
    MsgEntry entries[1];
} MsgTable;

/* menu/dbchar.sta */
typedef struct {
    TableHeader hdr;
    DbCharEntry entries[1];
} DbCharTable;

/* menu/dbmap.sta: per map, its number of enemies, which DbMapProc_DrawInfo divides the kills by. */
typedef struct {
    s16 total;
    s16 id;
} DbMapStat;

/* menu/itemmenu.tbl: the item lists the item menus page through (ItemSort_GetEntry). */
typedef struct {
    s16 count;
    s8 items[14];
} ItemList;

typedef union {
    s32 w;
    u8 b[4];
} Rec4d;

extern MenuDialog menu_dialog;
extern UiAnimDraw dbitem_list_draw;
extern MenuDialog load_card_dialog;
extern MenuDialog load_slot_dialog;
extern UiAnim ui_anims[24];
extern HudSplat hud_splats[2];
extern s32 ui_anims_key_count[];
extern s8 debug_text_chars[];

void PressStart_DrawBg(MenuEvent *ev);
void PressStart_Draw(MenuEvent *ev);
void Databook_LoadRes(MemPool *pool);
void Databook_UpdateWrap(MenuEvent *ev);
void DbChar_UpdateWrap(MenuEvent *ev);
void DbItem_DrawRing(s32 item, f32 angle);
void DbItem_DrawStats(f32 angle);
void DbItem_BuildList(s32 category);
void DbItem_Update(MenuEvent *ev);
void DbItem_SetupList(void);
s32 DbMap_GetEnemyCount(s32 area);
void DbMap_UpdateWrap(MenuEvent *ev);
void DemoNotice_Draw(MenuEvent *ev);
void DemoEnd_Draw(MenuEvent *ev);
void Font_DrawDebugText(void);
void Font_UploadTexture(void);
void Hud_ClearPipFades(void);
void Hud_DrawSplatter(void);
void Hud_DrawMain(MenuEvent *ev);
void Hud_DrawOverlay(void);

extern s32 hud_letterbox;

void Option_Draw(MenuEvent *ev);
s32 Hud_IsWorldActive(void);
void Hud_UpdateSplatter(void);
void Hud_Update(MenuEvent *ev);
s32 ItemMenu_IsAmmo(s32 item);
s32 Item_GetMaxDurability(s32 id);
void SaveMenu_LerpSlotRow(f32 *out_x, f32 *out_y, u8 *out_rgba, f32 pos);
void SaveMenu_SetClearData(s32 clear);
void Loading_DrawFrame(MenuEvent *ev);
void Option_SetFirstSetup(s32 first_setup);
void MenuDialog_Update(MenuEvent *ev);
void MenuStack_Push(s32 menu);
s32 MenuStack_Pop(void);
s8 *Save_GetSlotInfo(s32 unused);
void Menu_SaveOptions(void);
void Menu_RestoreOptions(void);
void Text_DrawGlyphs(s32 mode);
void Menu_FreeTitleRes(void);
void Menu_FreeSystemRes(void);
void Menu_LoadGameRes(MemPool *pool);
void Menu_DrawItemDesc(s32 shown, s32 item);
void Menu_DrawItemStatsRing(s32 item_id, f32 angle);
void Menu_DrawSlotCursorRing(s32 slot, f32 angle);
void Menu_DrawSwingTopRight(f32 angle);
void Menu_DrawSwingTopLeft(f32 angle);
void Menu_DrawSwingLeft(f32 angle);
void Menu_DrawSwingBottomRight(f32 angle);
s32 Menu_GetCursor(s32);
void Menu_LoadSystemRes(void);
void Menu_LoadTitleRes(void);
void Menu_ResetItemDescFade(void);
void Menu_Update(void);
void Menu_SetCursor(s32, s32);
void Menu_ShowSwingLists(s32 mask);
void Menu_SetHpMpDiff(s32 hp_diff, s32 mp_diff);
s32 Title_GetCardKinds(void);
s32 Title_ScanCard(s32 port);
s32 Msg_Close(void);
void Msg_Draw(void);
f32 MenuDialog_GetAlpha(void);
void Msg_ShowById(s32 msg_id);
void ShopDialog_DrawSell(MenuEvent *ev);
void ShopDialog_DrawDeposit(MenuEvent *ev);
void ShopDialog_DrawWithdraw(MenuEvent *ev);
void ShopDialog_DrawRepair(MenuEvent *ev);
void ShopDialog_DrawBuy(MenuEvent *ev);
void ShopDialog_DrawHeal(MenuEvent *ev);
u8 Option_GetSeLevel(void);
u8 Option_GetScreenRatio(void);
u8 Option_GetVibration(void);
u8 Option_GetControlType(void);
u8 Option_GetOutputMode(void);
u8 Option_GetBrightness(void);
void Option_Store(GameOptions *opts);
void Option_Load(GameOptions *opts);
const char *PauseMenu_GetEntry(s32 entry);
void Pause_DrawText(MenuEvent *ev);
void LoadMenu_UpdatePortFlags(s32 port, Flags8 *flags);
void ShopMenu_DrawItemInfoRing(s32 item, s32 page, f32 ang);
void ShopMenu_DrawItemStatsRing(s32 item, f32 ang);
void ShopMenu_DrawCategoryRing(s32 category, s32 page, f32 ang);
void Shop_Update(MenuEvent *ev);
void Shop_ClearNewMarks(void);
void Shop_ClearNewMarksIfShown(void);
const u8 *Merchant_GetLabel(s32);
void Title_DrawLogo(MenuEvent *ev);
void TitleMenu_Draw(MenuEvent *ev);
void Title_DrawCardCheck(MenuEvent *ev);
void Title_UpdateLogo(MenuEvent *ev);
void UiAnim_Get(s32, UiAnim **);
s32 UiAnim_IsDone(s32 i);
void UiAnim_SetVisible(s32 i, s32 on, s32 reset);
void UiAnim_UpdateAll(void);
void Ui_FlushSprites(void);
void Ui_DrawSideArrows(s32 x0, s32 y0, s32 x1, s32 y1, f32 u0, f32 u1, f32 alpha);
void Ui_DrawScrollFrameEx(s32 shown, s32 show_arrows, s32 first, s32 last, s32 row);
void Ui_DrawScrollFrame(s32 shown, s32 first, s32 last, s32 row);
s32 Ui_IsImageLoading(void);
void Ui_LoadAreaImage(s32 area);
void Ui_LoadCharImage(s32 id);
void Ui_LoadMapSheet(s32 sheet);
void Ui_LoadItemImage(s32 id);
void Ui_LoadItemImageSmall(s32 id, s32 slot);
void Ui_Nop(void);
void Ui_SetAlphaClamped(s32 alpha);
void UiProc_SetRedTable(sptr table, s32 count);
void Ui_SetScrollSpeed(f32 speed);
void Databook_Draw(MenuEvent *ev);
void DbChar_Draw(MenuEvent *ev);
char *DbChar_GetName(s32 creature);
void DbItem_Draw(MenuEvent *ev);
void DbMap_Draw(MenuEvent *ev);
void Ending_OpenSaveMenu(MenuEvent *ev);
void Ending_PlayMovie(MenuEvent *ev);
void Font_Load(MemPool *pool);
void Hud_AddSplatter(Vec *pos, s32 kind);
void ItemMenu_Draw(MenuEvent *ev);
void ItemMenu_Update(MenuEvent *ev);
void SaveMenu_DrawCardSelect(MenuEvent *ev);
void SaveMenu_DrawSlotList(MenuEvent *ev);
void SaveMenu_UpdateSlotList(MenuEvent *ev);
void SaveMenu_UpdateCardSelect(MenuEvent *ev);
void Loading_Nop(MenuEvent *ev);
void LoadMenu_DrawSlotList(MenuEvent *ev);
void MenuDialog_Draw(MenuEvent *ev);
void Menu_DrawWrap(void);
void Menu_Draw(void);
void Movie_Play(const char *path);
void Menu_Open(u8 menu);
s32 Option_GetMoveEffect(void);
void PauseMenu_Update(MenuEvent *ev);
void LoadMenu_DrawCardSelect(MenuEvent *ev);
void LoadMenu_UpdateSlotList(MenuEvent *ev);
void LoadMenu_UpdateCardSelect(MenuEvent *ev);
void Shop_Draw(MenuEvent *ev);
void Status_Draw(MenuEvent *ev);
void Option_Update(MenuEvent *ev);
void Pause_HandleEvent(MenuEvent *ev);
void GameOver_DrawFrame(MenuEvent *ev);
void GameOver_Update(MenuEvent *ev);
void PressStart_Update(MenuEvent *ev);
void DemoNotice_Update(MenuEvent *ev);
void DemoEnd_Update(MenuEvent *ev);
void Option_CloseSetupNotice(MenuEvent *ev);
void SaveMenu_ConfirmQuit(MenuEvent *ev);
void Merchant_Draw(MenuEvent *ev);
void Merchant_Update(MenuEvent *ev);
void TextParam_Init(TextParam *t, const void *text, u64 len);
s32 Text_Render(TextParam *t, UiColor col);
void Text_Draw(f32 x, f32 y, const char *str, s32 align, UiColor color, f32 scale);
void Text_DrawFixedPitch(
        f32 x, f32 y, const char *str, u32 align, s32 spacing, UiColor color, f32 scale);
void Text_DrawSpaced(
        f32 x, f32 y, s32 spacing, const char *str, u32 align, UiColor color, f32 scale);
f32 Text_MeasureWidth(const u16 *s, s32 spacing, f32 scale, f32 width_scale);
const u16 *Text_ParseEscape(const u16 *s, u8 *out);

extern s32 dbchar_ids[];
extern s32 dbchar_cursor[];
extern DbItemPage dbitem_page;
extern ItemMenuState item_menu;
extern HudGauge hud_hp_gauge;
extern HudGauge hud_mp_gauge;
extern SlotMenuState save_slot_menu;
extern MenuDialog save_card_dialog;
extern PauseMenuState pause_menu_state;
extern CardMenuState save_card_menu;
extern f32 option_list_pos[];
extern SlotMenuState load_slot_menu;
extern ShopScreen shop_screen;

void UiAnim_Set(s32 i, UiAnimDraw *draw, UiAnimList *list);
s32 UiAnim_SetTarget(s32 anim, s32 direct, f32 target);
void UiProc_SetBadgeTable(s32 *table, s32 count);
void UiProc_SetMarkedKeys(s32 key_a, s32 key_b);
void Ui_DrawSpriteRotated(
        Texture *tex, const f32 *rect, const f32 *uv, const UiColor *color, f32 angle, s32 unused);
void Ui_DrawSprite(Texture *tex, const f32 *rect, const f32 *uv, const UiColor *color,
        const Mtx2 *m, s32 mode);
void Ui_SetPool(MemPool *pool);
void Ui_DrawElemWrap(UiElem *e, UiSpriteGroup *g);
void Ui_DrawImage(UiElem *elem);
void Menu_DrawItemImageRing(s8 *arg_in, f32 angle);
void Menu_DrawFrame(f32 slide, s32 first, s32 last, s32 row);
void Menu_DrawHpMpRing(f32 angle, s16 *hp_mp);
void Menu_DrawWeightRing(f32 angle, struct ActorCtl *ctl);
void Menu_DrawStatRing(f32 angle, u16 *stats, u16 *damage, u16 *stats_diff, u16 *damage_diff);
u32 Menu_PackStatValue(s32 id, u16 *stats, u16 *damage, u16 *stats_diff, u16 *damage_diff);
void MenuProc_DrawStatValue(UiSpriteDraw *s, s32 id, u32 mode, u32 pair);
void DbCharProc_DrawInfo(UiSpriteDraw *spr, s32 pane, u32 mode, s32 arg);
void PressStartProc_DrawBg(UiSpriteDraw *draw, s32 id, u32 mode);
void *Menu_GetStateBuf(s32 small);
void Menu_SetOverlayColor(UiColorF *color);
s32 Menu_GetId(void);
void Menu_Request(s32 menu);
void Msg_SetPool(MemPool *pool);

extern MemPool *msg_pool;

const char *Msg_GetText(s32 id);
s32 Msg_ShowWrap(const char *text, s32 time);
void MenuDialog_Open(MenuDialog *d);
void MenuDialog_Init(MenuDialog *d, s32 msg, s32 prompt, void (*on_ready)(MenuEvent *),
        void (*on_draw)(MenuEvent *), f32 scale);
void LoadMenu_LeaveOnOk(MenuEvent *ev);
void LoadMenu_ReturnToList(MenuEvent *ev);
void LoadMenu_FinishLoad(MenuEvent *ev);
void LoadMenu_ScanCard(MenuEvent *ev);
void LoadMenu_CloseNoticeCheckCard(MenuEvent *ev);
void LoadMenu_CloseNotice(MenuEvent *ev);
void Option_DrawSetupBackground(MenuEvent *ev);
void SaveMenu_DrawSlotText(UiSpriteDraw *spr, s32 unused, u32 kind, s32 slot);
void SaveMenu_ScanCard(MenuEvent *ev);
void SaveMenu_CloseNotice(MenuEvent *ev);
void SaveMenu_UpdatePortFlags(s32 port, Flags8 *flags);
DbCharEntry *DbChar_Find(s32 id);
char *DbTable_GetText(TextTable *table, s32 id);
char *DbTable_GetName(TextTable *table, s32 id);
TextTable *DbItem_GetTable(void);
TextTable *DbChar_GetTable(void);
TextTable *DbMap_GetTable(void);
char *DbChar_GetText(s32 creature);
char *DbMap_GetText(s32 area);
char *DbMap_GetLocationName(s32 area);
s32 ItemSort_GetEntry(s32 list, s32 *pos);
s32 ItemSort_GetItem(s32 idx);
char *DbChar_GetListName(s32 creature);
void DbCharProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list);
void DbChar_CalcStatBars(
        u16 *stats, u16 *damage, u16 *stats_diff, u16 *damage_diff, DbCharEntry *entry);
char *DbItem_GetListName(s32 item);
void DbItemProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list);
void Option_LerpLayout(s32 row, UiAnimDraw *draw, UiAnimList *list);
void Hud_Reset(MenuEvent *ev);
char *DbItem_GetText(s32 item);
char *DbItem_GetName(s32 item);
void PauseMenu_Reset(MenuEvent *ev);
void PauseMenu_HandleInput(MenuEvent *ev);
void GameOver_Reset(MenuEvent *ev);
void ShopDialog_DrawBackground(MenuEvent *ev);
void Shop_ConfirmRepair(MenuEvent *ev);
void Shop_ConfirmHeal(MenuEvent *ev);
void Shop_WithdrawQuantity(MenuEvent *ev);
void Shop_DepositQuantity(MenuEvent *ev);
void Shop_ConfirmSell(MenuEvent *ev);
void Shop_BuyQuantity(MenuEvent *ev);
void Title_UpdateCardCheck(MenuEvent *ev);
void Title_PlayOpening(MenuEvent *ev);
void Title_UpdateOpening(MenuEvent *ev);
void TitleMenu_Update(MenuEvent *ev);
void Title_PlayPrologue(MenuEvent *ev);
void Title_StartNewGame(MenuEvent *ev);
u8 Option_GetBgmLevel(void);
void Menu_DrawHelpText(s32 menu, s32 help);
void Menu_DrawSlotLabel(f32 slide, s32 slot);

extern ShopDeal shop_deal;
/* Strings the UI draws or formats. */
extern const s16 hud_equip_slot_ids[7];
extern MenuHandler menu_update_handlers[44];
extern MenuHandler menu_draw_handlers[44];
extern MenuHandler menu_bg_handlers[44];
/* A full-screen rectangle and its uv, for Ui_DrawSpriteRotated. */
extern f32 menu_screen_rect[4];
extern f32 menu_screen_uv[4];
/* Objects the UI units define, each declared once for every unit that uses it. */
extern f32 dbchar_angle;
extern s32 dbchar_hp;
extern UiAnimDraw dbchar_list_draw;
extern Mtx2 dbchar_info_identity;
extern s32 *dbitem_ids;
extern s32 dbitem_found_percent;
extern UiElem dbmap_window;
extern f32 game_over_cursor_alpha;
extern Mtx2 soul_pot_identity;
extern UiAnimDraw item_menu_list_draw;
extern Mtx2 item_menu_info_identity;
extern Mtx2 save_slot_text_identity;
extern f32 menu_swing_angles[4];
extern GameOptions option_edit;
extern MsgBox msg_box;
extern TextParam msg_text;
extern UiAnimDraw option_sound_draw;
extern MenuDialog option_dialog;
extern UiAnimDraw option_main_draw;
extern UiAnimDraw option_controller_draw;
extern UiAnimDraw option_screen_draw;
extern Mtx2 option_key_assign_identity;
extern Mtx2 option_controller_identity;
extern Mtx2 option_screen_identity;
extern Mtx2 option_sound_identity;
extern Mtx2 option_main_identity;
extern Mtx2 option_slider_identity;
extern MenuDialog shop_dialog;
extern Mtx2 shop_info_identity;
extern Mtx2 shop_category_identity;
extern UiElem shop_info_window;
extern UiElem shop_stats_window;
extern Mtx2 shop_info_identity_b;
extern Mtx2 shop_stats_identity;
extern UiAnimDraw merchant_anim_draw;
extern UiAnimDraw title_menu_draw;
extern Vec title_logo_rect;
extern MenuDialog title_card_dialog;
extern Mtx2 ui_proc_draw_icon_identity;
extern Mtx2 ui_elem_identity;
extern ImageSlot *item_image_small_slots[];
extern UiColor ui_image_color;
extern UiSprite ui_image_sprite;
extern ImageSlot *ui_image_slot;
extern UiElem menu_item_image_elem;
extern f32 ui_side_arrow_phase;
extern f32 ui_scroll_bar_pos_b;
extern s32 ui_item_image_id;
extern s32 ui_char_image_id;
extern s32 ui_area_image_id;
extern s32 ui_map_sheet_id;
extern f32 slot_cursor_phase;
extern f32 menu_cursor2_target_y;
extern f32 menu_cursor2_target_x;
extern f32 menu_cursor_target_y;
extern f32 menu_cursor_target_x;
extern s32 menu_hp_diff;
extern s32 menu_mp_diff;
extern f32 menu_cursor_spin;
extern f32 menu_cursor_spin_speed;
extern f32 menu_cursor_x;
extern f32 menu_cursor_y;
extern f32 menu_cursor2_x;
extern f32 menu_cursor2_y;
extern UiElem menu_image_elem;
extern s32 menu_status_shown;
extern s32 menu_status_fading;
extern f32 press_start_time;
extern f32 press_start_exit_time;
extern s16 press_start_glow;
extern s32 press_start_waiting;
extern f32 press_start_glow_alpha;
extern u8 press_start_next_menu;
extern s16 press_start_logo_alpha[2];
extern s16 press_start_prompt_alpha[2];
extern s16 press_start_glow_step;
extern f32 press_start_bg_alpha;
extern f32 press_start_sprite_alpha;
extern char *str_push_start;
extern f32 dbitem_angle;
extern u32 dbchar_killed_percent;
extern s32 dbchar_count;
extern s32 dbitem_tab;
extern s32 dbitem_count;
extern f32 dbitem_label_slide;
extern f32 dbitem_label_delay;
extern s32 dbitem_category;
extern UiAnimDraw dbmap_list_draw;
extern Mtx2 dbmap_info_identity;
extern u32 dbmap_visited_percent;
extern s32 dbmap_count;
extern f32 dbmap_angle;
extern s32 databook_tab;
extern MemPool *volatile databook_pool;
extern TextTable **dbitem_txm;
extern TextTable **dbchar_txm;
extern s16 **itemsort_tbl;
extern s16 *item_sort_order;
extern ItemList **itemmenu_tbl;
extern u8 databook_tab_menus[4];
extern f32 *databook_tab_pos;
extern char *databook_area_name;
extern char *databook_area_text;
extern f32 databook_angle;
extern f32 demo_notice_alpha;
extern f32 demo_notice_time;
extern s32 demo_notice_step;
extern f32 demo_end_fade_alpha;
extern f32 demo_end_alpha;
extern f32 demo_end_time;
extern s32 demo_end_step;
extern s32 staff_roll_buf;
extern struct CreditsFile *staff_roll_data;
extern s32 *staff_roll_work;
extern struct CreditsFile **staff_roll_file;
extern s32 debug_text_len;
extern s32 debug_text_color_count;
extern MemPool *font_pool;
extern MemPoolBlock *font_tex_file;
extern s32 game_over_state;
extern s32 game_over_dim_time;
extern s32 game_over_text_alpha;
extern s32 game_over_cursor;
extern f32 ui_clock;
extern s32 hud_world_active;
extern f32 hud_hp_bar;
extern f32 hud_mp_bar;
extern s32 hud_reset_pending;
extern f32 hud_hand_change_timer;
extern s32 hud_shown_hp;
extern s32 hud_shown_mp;
extern s32 hud_last_right_weapon;
extern s32 hud_last_hand;
extern s32 soul_pot_cursor;
extern s32 item_menu_draw_flag;
extern s32 item_menu_mode;
extern s32 soul_pot_left;
extern s32 soul_pot_total;
extern s32 item_menu_place_mode;
extern s32 item_menu_count;
extern s32 soul_pot_scroll;
extern s32 item_menu_dim_alpha;
extern s32 *item_menu_items;
extern f32 *item_menu_item_pos;
extern f32 item_menu_angle;
extern f32 soul_pot_x;
extern char item_menu_text_buf[0x100];
extern f32 save_slot_scroll;
extern s32 save_clear_data;
extern s32 text_glyph_count;
extern s32 menu_cursors[2];
extern f32 menu_enter_time;
extern struct MemPool *menu_res_pool;
extern s32 menu_stack_depth;
extern s32 menu_swing_mask;
extern s64 menu_stick_dirs;
extern s32 menu_stick_repeat;
extern f32 menu_exit_fade;
extern f32 menu_event_timer;
extern f32 menu_dim_alpha;
extern f32 menu_dialog_dim_alpha;
extern f32 menu_flag_dim_alpha;
extern s32 menu_current;
extern s32 menu_last_event;
extern ArrowSwing option_arrow_swing;
extern OptionMenu option_menu;
extern OptionRows option_rows;
extern CardMenuState load_card_menu;
extern s32 option_back_done;
extern s32 option_close_done;
extern s32 option_list_mode;
extern UiColor option_setup_dim_color;
extern s32 option_first_setup;
extern const char *option_controller_labels[2];
extern const char *option_on_off[2];
extern s32 option_screen_panel_id;
extern s32 option_controller_ids[2];
extern s32 option_key_assign_id;
extern f32 option_frame_slide;
extern s32 pause_menu_leave_flag;
extern s32 pause_menu_list_mode;
extern s32 pause_menu_ids[];
extern UiAnimDraw pause_menu_draw;
extern f32 load_slot_scroll;
extern s32 shop_new_marks[];
extern ShopList shop_list;
extern s32 shop_tab;
extern s32 shop_item_count;
extern f32 shop_label_slide;
extern f32 shop_label_delay;
extern s32 shop_place_mode;
extern s32 shop_count_before;
extern s32 shop_category;
extern s32 *shop_items;
extern f32 *shop_item_pos;
extern f32 shop_info_angle;
extern f32 shop_stats_angle;
extern f32 shop_status_angle;
extern s32 item_desc_alpha;
extern f32 shop_cursor_phase;
extern f32 help_text_time;
extern f32 shop_orbit_y;
extern f32 shop_orbit_x;
extern f32 shop_orbit_b_y;
extern f32 shop_orbit_b_x;
extern s32 shop_menu_page;
extern s32 shop_menu_category;
extern s32 help_text_id;
extern f32 status_angle;
extern s32 merchant_list_keys[];
extern f32 merchant_frame_slide;
extern f32 text_glyph_height;
extern s32 title_card_check_step;
extern s32 title_card0_has_saves;
extern s32 title_card1_has_saves;
extern s32 title_card0_has_options;
extern s32 title_card1_has_options;
extern s32 title_dialog_timer;
extern s32 title_dialog_unk;
extern s32 title_dialog_fade_step;
extern s32 title_card_start_anyway;
extern s32 title_card_retry;
extern f32 title_logo_time;
extern s32 title_save_check_port;
extern s32 title_save_check_step;
extern s32 title_prologue_pending;
extern s32 title_card_msg;
extern f32 title_card_msg_y;
extern f32 title_card_check_delay;
extern s32 title_menu_ids[2];
extern s32 title_card_scan_step;
extern sptr ui_badge_table;
extern s32 ui_badge_count;
extern sptr ui_red_table;
extern s32 ui_red_count;
extern f32 ui_scroll_bar_pos;
extern f32 ui_arrow_alpha;
extern f32 ui_scroll_frame_slide;
extern f32 ui_scroll_frame_ex_slide;
extern s32 ui_marked_key_a;
extern s32 ui_marked_key_b;
extern s32 ui_sprite_count;
extern Texture *ui_sprite_tex;
extern s32 ui_alpha;
extern MemPool *ui_pool;
extern f32 ui_scroll_speed;
extern u8 menu_list_items_buf[4096];
extern u8 menu_list_pos_buf[4096];

/* Objects a UI unit defines after the functions that use them. */

/* The stream the ending plays: its path, then a word retail sets to text_start. */
typedef struct {
    char path[0x90];
    void (*entry)(void);
    s32 pad_94[0x1F];
} DemoStreamFile;

extern const DemoStreamFile demo_end_stream_file;
extern const u8 debug_font_pixels[0x1000];
extern Qword item_menu_dim_rect[0x1];
extern Qword item_menu_dim_uv[0x1];
extern const Vec text_trail_offsets[0x9];
extern const Vec text_spread_offsets[0x9];
extern Qword shop_dialog_bg_rect[0x1];
extern Qword shop_dialog_bg_uv[0x1];
extern Qword option_dim_rect[0x1];
extern Qword option_dim_uv[0x1];
extern s32 option_sound_ids[0x4];
extern s32 option_main_ids[0x4];
extern s32 option_screen_ids[0x4];
extern const char *option_screen_labels[0x4];
extern const char *option_sound_labels[0x4];
extern const char *option_key_names[0x18];
extern const char *option_control_type_names[0x8];
extern const char *option_ratio_names[0x4];
extern const char *option_output_names[0x4];
extern char str_new_game[0x10];
extern char str_load_game[0x10];
extern Qword ui_scroll_track_ex[0x1];
extern Qword ui_scroll_track[0x1];
extern f32 option_list_pos[0x4];
extern u16 soul_pot_points[];
extern Mtx2 dbitem_info_identity;
extern UiElem item_menu_window;
#endif
