#include "game/player.h"
#include "game/ui.h"
#include "game/math.h"
#include "common.h"
#include "game/sound.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
s32 merchant_cursor[0x4];

static void Merchant_DrawStatus(MenuEvent *ev, f32 slide);
static void Merchant_HandleInput(MenuEvent *ev);
static void MerchantProc_Pos(s32 idx, UiAnimDraw *draw, UiAnimList *list);

void Merchant_Draw(MenuEvent *ev) {
    UiColor col;

    Menu_ShowSwingLists(0xC);
    if (!(merchant_frame_slide <= -2.49f)) {
        Merchant_DrawStatus(ev, merchant_frame_slide);
    }
    if (ev->menu == 0x1F) {
        merchant_frame_slide = Approachf(merchant_frame_slide, -0.02f, 3.5f);
        col.w = 0x80FFFFFF;
        if (merchant_cursor[0] >= 0) {
            Text_Draw(622.0f, 17.0f, Msg_GetText(merchant_cursor[0] + 0x8C), 2, col, 1.0f);
        }
    } else {
        merchant_frame_slide = Approachf(merchant_frame_slide, -2.99f, 3.5f);
    }
}

static void Merchant_DrawStatus(MenuEvent *ev, f32 slide) {
    u16 *stats;
    u16 *attack;
    ActorCtl *ctl;
    PlayerData *pd;

    PlayerData_Get();
    ctl = Player_GetBodyState();
    pd = PlayerData_Get();
    if (Player_Exists()) {
        stats = ctl->stats;
        attack = ctl->attack;
    } else {
        return;
    }
    Menu_DrawStatRing(slide, stats, attack, 0, 0);
    Menu_DrawHpMpRing(slide, pd);
    Menu_SetHpMpDiff(0, 0);
    Menu_DrawWeightRing(slide, ctl);
    UiAnim_UpdateAll();
    Menu_DrawFrame(slide, 1, 4, merchant_cursor[0]);
}

void Merchant_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    switch (ev->event) {
    case 0x19:
        merchant_cursor[0] = 0;
        draw = merchant_anim_draw;
        list.keys = merchant_list_keys;
        list.count = 4;
        list.lookup = Merchant_GetLabel;
        list.pos = -3.0f;
        list.place = MerchantProc_Pos;
        list.elem_of = 0;
        list.step = 0;
        UiAnim_Set(0, &draw, &list);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(0, 1, merchant_cursor[0]);
        break;
    case 0x16:
        Merchant_HandleInput(ev);
        break;
    }
}

static void Merchant_HandleInput(MenuEvent *ev) {
    s32 buttons;
    s32 cursor;

    buttons = ev->buttons;
    cursor = merchant_cursor[0];
    if (buttons & 0x10) {
        cursor -= 1;
        if (cursor < 0) {
            cursor = 3;
        }
    } else if (buttons & 0x40) {
        cursor += 1;
        if (cursor > 3) {
            cursor = 0;
        }
    } else if (buttons & 0x2000) {
        shop_screen.page = cursor + 1;
        ev->menu_arg = shop_screen.page;
        ev->menu = 0x22;
        MenuStack_Push(0x1F);
        UiAnim_SetVisible(0, 0, 0);
        ev->buttons = 0;
        ev->event = 0x1A;
        Snd_PlaySe(0x69, ev->se_volume);
    } else if (buttons & 0x4000) {
        merchant_cursor[0] = 0;
        UiAnim_SetVisible(0, 0, 0);
        ev->menu = 0x12;
        ev->buttons = 0;
        ev->event = 0x1A;
        Shop_ClearNewMarksIfShown();
        Shop_ClearNewMarks();
        Snd_PlaySe(0x65, ev->se_volume);
    }
    if (UiAnim_SetTarget(0, 0, merchant_cursor[0]) != 0) {
        if (merchant_cursor[0] != cursor) {
            Snd_PlaySe(0x66, ev->se_volume);
        }
        merchant_cursor[0] = cursor;
    }
    ev->buttons = 0;
}

static void MerchantProc_Pos(s32 idx, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;

    UiAnim_Get(0, &anim);
    draw->t = (f32)(list->pos - (f32)idx);
}

const u8 str_buy_item[0x10] = "BUY ITEM\000\000\000\000\000\000\000\000";
const u8 str_sell_item[0x10] = "SELL ITEM\000\000\000\000\000\000\000";
const u8 str_put_item[0x10] = "PUT ITEM\000\000\000\000\000\000\000\000";
const u8 str_draw_item[0xa] = "DRAW ITEM\000";

s32 merchant_menu_labels[0x8] = { (s32)str_buy_item, (s32)str_sell_item, (s32)str_put_item,
    (s32)str_draw_item };

s32 Merchant_GetLabel(s32 i) {
    if (i < 0 || i > 4) {
        return 0;
    }
    return merchant_menu_labels[i];
}

s32 merchant_list_keys[0x4] = { 0, 1, 2, 3 };

UiAnimKey merchant_anim_keys[8] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 },
    { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

f32 merchant_frame_slide = -2.99f;
UiAnimDraw merchant_anim_draw = { 0, 5, 0, merchant_anim_keys, 7, -3.0f, 0, 0 };
