/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_UI_TYPES_H
#define GAME_UI_TYPES_H

#include "common.h"
#include "game/texture.h"
#include "game/math.h"

/* A colour as a word, as bytes and as channels. */
typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 2;
    } f;
} Flags8_6x2;

typedef struct {
    union {
        u32 w;
        u8 b[4];
        Color c;
    };
} UiColor;

/* A colour as four floats (0..256 per channel). */
typedef struct {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} UiColorF;

/* What a menu handler gets each frame (menu_bss_004A0B20, passed to the menu's update and draw
 * functions, the shop's confirm procs and the MenuDialog callbacks). */
typedef struct MenuEvent {
    s32 event; /* 0x00 what the handler switches on (0x16 every frame, 0x19 on entry) */
    u32 buttons; /* 0x04 pressed: 0x2000 confirm, 0x4000 cancel */
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    s8 unk_C; /* 0x0C the help line Menu_Draw shows */
    u8 unk_D;
    u8 se_volume; /* 0x0E the volume the handler's Snd_PlaySe calls take */
    u8 unk_F;
    struct MemPool *pool; /* 0x10 the menus' pool (Menu_LoadGameRes) */
    union {
        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
        } f;
        u32 w;
    } unk_14;
    u8 pad_18[0x18];
} MenuEvent;

/* A menu's update, draw or background function (the tables indexed by menu id). */
typedef void (*MenuHandler)(MenuEvent *ev);

/* A message box a menu runs (MenuProc_Set fills one, MenuProc_Run makes it the current one):
 * the message, its button prompt and what is called once it has faded in and each frame. */
typedef struct {
    s32 msg; /* 0x00 Msg_GetText id */
    s32 prompt; /* 0x04 MenuProc_DrawConfirm's button line: 1, 2, 3 or 4 */
    void (*on_ready)(MenuEvent *ev); /* 0x08 MenuProc_CheckReady, once alpha passes 0x74 */
    void (*on_draw)(MenuEvent *ev); /* 0x0C MenuProc_DrawList, each frame */
    f32 scale; /* 0x10 the message's text scale */
    f32 x; /* 0x14 added to the message's position */
    f32 y;
    s32 alpha; /* 0x1C 0..0x7F, MenuProc_DrawList fades it in and out */
    s32 unk_20;
} MenuDialog;

/* The options (Option_Get*; Save_BuildOptions sets the defaults). */
typedef struct {
    u8 brightness; /* 0..0x40, 0x20 neutral: ScreenFx_DrawFade brightens or darkens by it */
    u8 output_mode; /* Snd_SetOutputMode */
    u8 screen_ratio; /* 4:3, 16:9, 16:9 letterboxed */
    u8 vibration; /* on/off, Vibe_Update */
    u8 se_volume; /* 0..0x40 */
    u8 bgm_volume; /* 0..0x40 */
    u8 unk_6;
    u8 control_type; /* 0..5, the key map */
    u8 move_effect; /* on/off */
    u8 unk_9;
    u8 pad_A[6];
} GameOptions;

/* One string for Text_Render (TextParam_Init sets the defaults). */
typedef struct {
    f32 x;
    f32 y;
    u8 align : 3; /* 0 from x, 1 centred on x, 2 ending at x */
    u8 period_break : 1; /* newlines ignored, a line break after each U+3002 */
    u8 fixed_pitch : 1; /* every glyph advances by spacing alone */
    u8 pad09[3];
    s16 spacing; /* added to each glyph's advance */
    u16 wrap_width; /* a new line when the pen passes it; 0 = no wrapping */
    u16 len;
    u16 wide; /* 1: text is wide characters already, 0: Shift-JIS */
    f32 fade_time; /* glyph n's alpha is scaled by fade_rate * (fade_time - n * fade_delay) */
    f32 fade_rate;
    f32 fade_delay;
    f32 scale;
    f32 width_scale;
    const void *text;
    u8 pad2C[4];
} TextParam;

/* A glyph Text_Render queued: the font texture, the screen rectangle, the texel rectangle. */
typedef struct {
    Texture *tex;
    f32 rect[4];
    s16 uv[4];
    UiColor color;
} TextGlyph;

/* One sprite of a layout group: the part of a texture drawn into a rectangle. */
typedef struct {
    s32 mode; /* 0x00 Ui_DrawSprite's mode; Ui_DrawList passes it to the proc */
    Texture *tex; /* 0x04 Tex_Find(hash) */
    u64 hash; /* 0x08 */
    f32 rect[4]; /* 0x10 left, top, right, bottom */
    Float4 uv; /* 0x20 */
} UiSprite;

/* The sprites a layout element draws. */
typedef struct {
    u32 count;
    UiSprite *sprites;
} UiSpriteGroup;

/* One element of a layout list: a sprite group placed on the screen. */
typedef struct {
    u32 group; /* 0x00 index into the layout's groups */
    s32 id; /* 0x04 Ui_DrawList passes it to the proc */
    s32 unk_8;
    f32 ofs_x; /* 0x0C added to the scaled sprite rectangle */
    f32 ofs_y;
    f32 scale_x; /* 0x14 */
    f32 scale_y;
    s32 unk_1C;
    s32 unk_20;
    f32 angle; /* 0x24 */
    s32 unk_28;
    f32 x; /* 0x2C the rotated rectangle is moved here */
    f32 y;
    f32 zoom_x; /* 0x34 a second scale, the one the game code sets */
    f32 zoom_y;
    UiColor color; /* 0x3C */
} UiElem;

/* A list of layout elements (what Ui_DrawList draws). */
typedef struct {
    u32 count;
    UiElem *elems;
} UiList;

/* One sprite of a layout element as Ui_DrawList hands it to the element's draw proc. */
typedef struct {
    Qword rect; /* 0x00 left, top, right, bottom, relative to x, y */
    Float4 uv; /* 0x10 */
    f32 unk_20; /* 0x20 1.0 */
    f32 unk_24; /* 0x24 1.0 */
    Texture *tex; /* 0x28 */
    UiColor color; /* 0x2C the element's colour in the GS range */
    f32 x; /* 0x30 the element's position */
    f32 y;
    f32 left; /* 0x38 the rectangle's top left corner on the screen */
    f32 top;
} UiSpriteDraw;

/* A layout element's draw proc: Ui_DrawList calls it for each sprite with the element's id,
 * the sprite's mode and the caller's argument. */
typedef void UiDrawProc(UiSpriteDraw *s, s32 id, u32 mode, s32 arg);

/* A menu layout file as Menu_LoadLayout unpacks it. */
typedef struct {
    UiList *lists[16]; /* 0x000 */
    UiSpriteGroup groups[64]; /* 0x040 */
    u8 **file; /* 0x240 the layout file */
    struct MemPoolBlock *tex_file; /* 0x244 its texture archive */
    u32 list_count; /* 0x248 */
    u32 tex_size; /* 0x24C */
} MenuLayout;

/* An entry of a list animation as UiAnim_Bind hands it to the draw: the entry's key, the id of
 * the layout element UiAnim_Draw drew it as, and what the list's lookup returned for the key. */
typedef struct {
    s32 key;
    s32 id;
    void *data;
} UiAnimEntry;

/* A key of a list animation: an entry at position t is drawn as layout element id. */
typedef struct {
    f32 t;
    s32 id;
} UiAnimKey;

/* How a list animation draws an entry (UiAnim_Draw): a layout element moved between the
 * elements its keys name. */
typedef struct {
    s32 layout; /* 0x00 menu layout */
    s32 list; /* 0x04 the layout's list */
    s32 elem; /* 0x08 the list's element that is drawn */
    UiAnimKey *keys; /* 0x0C */
    s32 key_count; /* 0x10 */
    f32 t; /* 0x14 the entry's position */
    UiAnimEntry *entry; /* 0x18 */
    UiDrawProc *proc; /* 0x1C UiProc_DrawText when 0 */
} UiAnimDraw;

/* The entries of a list animation and its position. */
typedef struct UiAnimList {
    s32 *keys; /* 0x00 the entries' keys */
    s32 count; /* 0x04 */
    f32 pos; /* 0x08 the list's position */
    void *(*lookup)(s32 key); /* 0x0C an entry whose lookup returns 0 is not drawn */
    s32 (*elem_of)(s32 key); /* 0x10 the element an entry is drawn with */
    void (*step)(s32 i); /* 0x14 moves the position, instead of UiAnim_Step */
    void (*place)(s32 i, UiAnimDraw *d, struct UiAnimList *l); /* 0x18 sets entry i's t */
    s32 unk_1C;
} UiAnimList;

typedef struct {
    u8 visible : 1; /* UiAnim_UpdateAll moves and draws only these */
    u8 direct : 1; /* move to the target without wrapping round */
    u8 state : 4; /* UiAnim_Step */
    u8 unk_6 : 2;
} UiAnimFlags;

/* A list animation: a list of entries drawn as layout elements that scroll to a target
 * position (ui_anims). */
typedef struct {
    UiAnimDraw draw; /* 0x00 */
    UiAnimList list; /* 0x20 */
    f32 target; /* 0x40 the position list.pos moves to */
    f32 delta; /* 0x44 how far it moves in a frame */
    UiAnimFlags flags; /* 0x48 */
    u8 pad_49[3];
} UiAnim;

/* A compass marker (hud_marker_bss_004B4BE0, two of them): Hud_RandomizeMarker starts one,
 * Hud_ResetMarkers counts it down, Hud_DrawCompass draws it. */
typedef struct {
    s32 life; /* 0x00 counts down from 60; the marker fades out below 56 */
    s32 delay; /* 0x04 counts down first; nothing is drawn until it is 0 */
    s32 drift_start; /* 0x08 below this life the marker sinks by life / drift_start a frame */
    f32 x; /* 0x0C screen position of its centre */
    f32 y;
    f32 scale_x; /* 0x14 times the texture's width and height */
    f32 scale_y;
    s32 flip_x; /* 0x1C 1 or -1, mirrors the quad */
    s32 flip_y;
    s32 tex; /* 0x24 which of the compass textures */
    u8 rgba[4]; /* 0x28 */
} HudMarker;

/* The option screen's state (Option_Open / Option_MainMenu): the main menu's cursor, the page
   shown (0 the main menu, 1 sound, 2 controller, 3 screen, 4 the quit dialog, 5 closing), the
   frames since the page changed, and flags. */
typedef struct {
    s32 cursor;
    s32 page;
    f32 time;
    Flags8 flags;
} OptionMenu;

/* The row cursor of each option page. */
typedef struct {
    s32 sound;
    s32 controller;
    s32 screen;
} OptionRows;

/* The swing of a pair of arrows (the option pages', the item icons'): angle steps 5 degrees a
   frame (mod 180), dx is 10 * sin(angle) and dx_neg its negative, added to the two arrow
   sprites' position. */
typedef struct {
    s32 angle;
    f32 dx;
    f32 dx_neg;
} ArrowSwing;

/* The slot list of the load and save menus: the selected slot (0..6, the card file
   SaveSys_StartWriteFile / SaveSys_StartReadFile use), the step of the load or save in progress, the
   list's scroll state and its timer (10 frames a step), the list's fade alpha (+8 a frame)
   and flags. */
typedef struct {
    s32 slot;
    s32 unk_4;
    s32 step;
    s32 scroll;
    s32 unk_10;
    u8 pad_14[4];
    f32 alpha;
    f32 scroll_time;
    Flags8 flags;
} SlotMenuState;

/* One memory card port as the load and save menus see it (SaveMenu_UpdateCardFlags,
   LoadMenu_UpdateCardFlags). */
typedef struct {
    Flags8 flags;
    u8 pad_1[3];
} SaveMenuCard;

/* The device select state of the load and save menus: the selected port (SaveSys_SetPort),
   the step of the card operation in progress, the fade alpha of the slots, the phase of the
   cursor's pulse (0.1 a frame), flags and each port's card flags. */
typedef struct {
    s32 port;
    s32 unk_4;
    s32 step;
    f32 alpha;
    f32 phase;
    Flags8 flags;
    u8 pad_15[3];
    SaveMenuCard card[2];
} CardMenuState;

/* The pause menu: each entry's position along the list (PauseMenu_Update copies them from
   the list animation), the selected entry (0..4) and a countdown PauseMenu_Open runs. */
typedef struct {
    f32 pos[6];
    s32 cursor;
    f32 delay;
    u8 pad_20[0x10];
} PauseMenuState;

/* The item info panes of the shop (ShopProc_DrawItemInfo), per pane: the item shown and its
   fade-in alpha (0 when the item changes, +0x10 a frame up to 0x80). */
typedef struct {
    s32 item[6];
    s32 alpha[6];
} ShopInfoFade;

/* menu.c's frame clock: Menu_ResetTimers sets fps to 60 and advances the HUD clock by
   60 / fps. */
typedef struct {
    s16 unk_0;
    u8 pad_2[0x1A];
    u32 fps;
} MenuClock;

/* The message box (Msg_Show / Msg_Draw): the text, its state (0 closed, 2, 3 and 5 the
   stages Msg_Show runs), the frames left in the stage, and flags (b0: Text_Render has
   drawn the whole text). */
typedef struct {
    char text[0x400];
    u8 pad_400[4];
    s32 state;
    f32 time;
    Flags8 flags;
} MsgBox;

/* The title menu: the selected entry (0 new game, 1 load game), the state (0 checking the
   card, 1 choosing, 2 leaving) and the frames since the state changed. */
typedef struct {
    s32 cursor;
    s32 state;
    f32 time;
    u8 pad_C[4];
} TitleMenu;

/* What the title menu leaves to: next_menu is the menu it hands on (7 new game, 9 load);
   flags b0: a save file was found, b1: new game chosen, b2: check the card first. */
typedef struct {
    s16 unk_0;
    u8 next_menu;
    u8 pad_3[9];
    Flags8 flags;
} TitleExit;

/* The databook's item pages (DbItem_Open / DbItem_Update): the selected entry, the state
   (1: switch to the list next_list, from ItemSort_GetEntry, once delay has run out), the
   page's fade-in alpha (+8 a frame up to 128) and flags. */
typedef struct {
    s32 cursor;
    s32 state;
    s32 next_list;
    f32 delay;
    f32 alpha;
    Flags8 flags;
} DbItemPage;

/* The databook's map page: the selected area; unk_8 is set to 10 when it changes. */
typedef struct {
    s32 cursor;
    u8 pad_4[4];
    f32 unk_8;
} DbMapPage;

/* The item menu: the selected item, the state of the action in progress (-1, 1, 2), a
   15-frame delay before it runs, and flags (b0: the delay has run out). */
typedef struct {
    s32 cursor;
    s32 state;
    f32 delay;
    Flags8 flags;
} ItemMenuState;

/* The deal the shop is making: the item (Shop_Open's id), the count chosen (1..99), the
   shop's mode (Shop_Open's) and pending, the mode copied there once the deal is confirmed
   for Shop_ApplyTransaction to carry out. */
typedef struct {
    u16 item;
    s16 count;
    u8 pad_4[4];
    s32 pending;
    s32 mode;
} ShopDeal;

/* The shop screen: the page shown (Shop_Update's mode; the HUD and the storage screen set
   it), the notice background's alpha, a countdown (10 frames after a deal) and flags. */
typedef struct {
    s32 page;
    s32 alpha;
    f32 delay;
    Flags8 flags;
} ShopScreen;

/* The shop's item list: the selected row, a state (1 after the list is rebuilt), a
   countdown (10 or 15 frames) and flags (b2 the list is shown; b6 is a 2-bit field
   Shop_ResetPrices tests and clears). */
typedef struct {
    s32 cursor;
    s32 state;
    u8 pad_8[4];
    f32 delay;
    Flags8_6x2 flags;
} ShopList;

/* A HUD gauge's number (Hud_UpdateGauges): it fades in (+8 a frame to 128) when the value
   changes, out after 120 frames; flags.b0 hides it after 160 frames until the value changes
   again. */
typedef struct {
    f32 alpha;
    f32 time;
    u8 pad_8[4];
    Bits8 flags;
} HudGauge;

/* The fade of one HUD list element (Hud_DrawStatus steps alpha by 16 between 0 and 128). */
typedef struct {
    u8 pad_0[8];
    f32 alpha;
    u8 pad_C[4];
} HudFade;

/* One of the HUD's seven shortcut slots (Hud_DrawShortcuts): the two sprite ids it covers
   and how they are drawn (mode 0 plain, 1 pulsing, 2 dimmed; Hud_UpdateWeaponSlots sets
   it from the equipped item). */
typedef struct {
    s32 id[2];
    u8 mode;
    u8 pad_9[7];
} HudShortcut;
#endif
