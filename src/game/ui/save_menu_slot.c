#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/stdio.h"
#include "game/sound.h"

/* The save slot each row of the slot list shows (-1: none). */
typedef struct {
    s32 slot[8];
} SlotRows;

extern SlotRows save_menu_slot_data_001F2A30;

static void SaveMenu_DrawSlotInfo(UiSpriteDraw *o, s32 unused, u32 id, s32 n);
static void Menu_LerpLayout(f32 *a0, f32 *a1, u8 *a2, f32 f);
static void SaveMenu_SelectSlot(MenuEvent *o);
static void SaveMenu_ConfirmOverwrite(MenuEvent *o);
static void SaveMenu_Save(MenuEvent *o);

/* .bss */
SlotMenuState save_menu_slot_bss_004A0FF0;
MenuDialog save_menu_slot_bss_004A0FC0;
s32 menu_cursors[0x2];
f32 save_menu_slot_sbss_0020211C;

void MenuProc_DrawItemList(MenuEvent *o) {
    f32 x;
    f32 y;
    UiColor c;
    SlotRows rows;
    UiElem it;
    UiList *l;
    UiSpriteGroup *base;
    s32 off;
    u32 j;
    s32 i;
    s32 v;
    s32 *p;
    s32 t;
    u32 k;

    rows = save_menu_slot_data_001F2A30;
    l = MenuLayout_Get(4)->lists[1];
    base = MenuLayout_GetGroups(4);
    Menu_ShowSwingLists(8);
    Ui_FlushSprites();
    if (o->event == 0x16) {
        save_menu_slot_bss_004A0FF0.alpha += 8.0f;
    }
    Ui_SetAlphaClamped((s32)save_menu_slot_bss_004A0FF0.alpha);
    switch (save_menu_slot_bss_004A0FF0.scroll) {
    case 1:
        save_menu_slot_sbss_0020211C = Approachf(save_menu_slot_sbss_0020211C, 2.0f, 2.0f);
        if (save_menu_slot_bss_004A0FF0.scroll_time < 0.0f) {
            save_menu_slot_bss_004A0FF0.scroll_time = 10.0f;
            save_menu_slot_bss_004A0FF0.scroll = 10;
            save_menu_slot_bss_004A0FF0.slot = 6;
            save_menu_slot_sbss_0020211C = 15.0f;
        } else {
            save_menu_slot_bss_004A0FF0.scroll_time -= 1.0f;
        }
        break;
    case 3:
        save_menu_slot_sbss_0020211C = Approachf(save_menu_slot_sbss_0020211C, 13.0f, 2.0f);
        if (save_menu_slot_bss_004A0FF0.scroll_time < 0.0f) {
            save_menu_slot_bss_004A0FF0.scroll_time = 10.0f;
            save_menu_slot_sbss_0020211C = 0.0f;
            save_menu_slot_bss_004A0FF0.scroll = 10;
            save_menu_slot_bss_004A0FF0.slot = 0;
        } else {
            save_menu_slot_bss_004A0FF0.scroll_time -= 1.0f;
        }
        break;
    case 10:
        save_menu_slot_sbss_0020211C =
                Approachf(save_menu_slot_sbss_0020211C, save_menu_slot_bss_004A0FF0.slot + 4, 5.0f);
        if (save_menu_slot_bss_004A0FF0.scroll_time < 0.0f) {
            save_menu_slot_bss_004A0FF0.scroll = 0;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 1;
        } else {
            save_menu_slot_bss_004A0FF0.scroll_time -= 1.0f;
        }
        break;
    default:
        save_menu_slot_sbss_0020211C =
                save_menu_slot_sbss_0020211C -
                (save_menu_slot_sbss_0020211C - (f32)(save_menu_slot_bss_004A0FF0.slot + 4)) / 4.0f;
        break;
    }
    i = 0;
    v = (s32)save_menu_slot_sbss_0020211C;
    p = rows.slot;
    for (; i < 5; i++) {
        if (v - 5 >= 0 && v - 5 < 7) {
            *p = v - 5;
        } else {
            *p = -1;
        }
        v++;
        p++;
    }
    j = 0;
    if (j < l->count) {
        off = 0;
        do {
            it = *(UiElem *)((s8 *)l->elems + off);
            Menu_LerpLayout(&x, &y, c.b, save_menu_slot_sbss_0020211C + (f32)(s32)j);
            it.x = x;
            it.y = y;
            it.color = c;
            t = rows.slot[((s32)save_menu_slot_sbss_0020211C + j) % l->count];
            if (t != -1) {
                Ui_DrawList(&it, &base[it.group], SaveMenu_DrawSlotInfo, t);
            }
            off += 0x40;
            j++;
        } while (j < l->count);
    }
    Ui_DrawScrollFrameEx(o->menu == 0xB, save_menu_slot_bss_004A0FF0.flags.f.b1, 1, 7,
            save_menu_slot_bss_004A0FF0.slot);
    Ui_FlushSprites();
    Ui_SetAlphaClamped(0x80);
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */

static void SaveMenu_DrawSlotInfo(UiSpriteDraw *o, s32 unused, u32 id, s32 n) {
    Mtx2 t = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    PlayerSummary *e = &card_options[SaveSys_GetPort()].slots[n];
    s32 s0 = Save_GetSlotInfo(0)[n];
    char buf[0x100] = { 0 };
    CardFiles b = { 0 };
    UiColor col;
    u8 f;

    col.w = 0x80808080;
    col.c.a = o->color.b[3] * 2;
    SaveSys_GetFileStates(&b);
    if (id < 2000) {
        t.x = o->x;
        t.y = o->y;
        Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &t, id);
        return;
    }
    if ((f = e->location) != 0 && s0 == 0) {
        switch (id) {
        case 2001:
            break;
        case 2002:
            if (e->new_game_plus) {
                col.c.r = 0x20;
                col.c.g = 0x20;
            }
            sprintf(buf, "SAVEDATA %d", n + 1);
            Text_Draw(o->left, o->top, buf, 0, col, 1.0f);
            break;
        case 2003:
            sprintf(buf, "HP %4d/%4d", e->hp, e->hp_max);
            Text_Draw(o->left, o->top, buf, 0, col, 0.9f);
            break;
        case 2004:
            sprintf(buf, "MP %4d/%4d", e->mp, e->mp_max);
            Text_Draw(o->left, o->top, buf, 0, col, 0.9f);
            break;
        case 2005:
            Text_Draw(o->left, o->top, "LOCATION", 0, col, 0.9f);
            break;
        case 2006:
            sprintf(buf, "TIME %2d:%2d:%2d", e->time_h, e->time_m, e->time_s);
            Text_Draw(o->left, o->top, buf, 0, col, 0.9f);
            break;
        case 2007:
            Text_Draw(o->left, o->top, DbMap_GetLocationName(f / 10), 0, col, 0.9f);
            break;
        }
    } else {
        switch (id) {
        case 2001:
            break;
        case 2002:
            if (b.slots[n] == 2 || b.sys[3] == 2 || s0 != 0) {
                col.w = 0x80404080;
                col.c.a = o->color.b[3] * 2;
                Text_Draw(o->left, o->top, Msg_GetText(0x69), 0, col, 1.0f);
            } else {
                Text_Draw(o->left, o->top, " EMPTY ", 0, col, 1.0f);
            }
            break;
        case 2005:
            Text_Draw(o->left, o->top, "LOCATION", 0, col, 0.9f);
            break;
        case 2003:
        case 2004:
        case 2006:
        case 2007:
            Text_Draw(o->left, o->top, "----", 0, col, 0.9f);
            break;
        }
    }
}

static void Menu_LerpLayout(f32 *a0, f32 *a1, u8 *a2, f32 f) {
    s32 i;
    UiList *l;
    UiElem A;
    UiElem B;
    f32 t;
    f32 u;

    i = f;
    l = MenuLayout_Get(4)->lists[1];
    A = l->elems[i % l->count];
    B = l->elems[(i + 1) % l->count];
    t = f - i;
    u = 1.0f - t;
    *a0 = A.x * t + B.x * u;
    *a1 = A.y * t + B.y * u;
    a2[0] = (s32)((f32)(u32)A.color.b[0] * t + (f32)(u32)B.color.b[0] * u);
    a2[1] = (s32)((f32)(u32)A.color.b[1] * t + (f32)(u32)B.color.b[1] * u);
    a2[2] = (s32)((f32)(u32)A.color.b[2] * t + (f32)(u32)B.color.b[2] * u);
    a2[3] = (s32)((f32)(u32)A.color.b[3] * t + (f32)(u32)B.color.b[3] * u);
    if (a2[0] == 0x7F) {
        a2[0] = 0x80;
    }
    if (a2[1] == 0x7F) {
        a2[1] = 0x80;
    }
    if (a2[2] == 0x7F) {
        a2[2] = 0x80;
    }
    if (a2[3] == 0x7F) {
        a2[3] = 0x80;
    }
}

void SaveMenu_HandleEvent(MenuEvent *ev) {
    switch (ev->event) {
    case 0x19:
        save_menu_slot_sbss_0020211C = 0.0f;
        save_menu_slot_bss_004A0FF0.slot = menu_cursors[SaveSys_GetPort()];
        save_menu_slot_bss_004A0FF0.flags.f.b0 = 1;
        save_menu_slot_bss_004A0FF0.alpha = 0;
        save_menu_slot_sbss_0020211C = save_menu_slot_bss_004A0FF0.slot + 1;
        break;
    case 0x16:
        if (save_menu_slot_bss_004A0FF0.flags.f.b0) {
            SaveMenu_SelectSlot(ev);
            ev->buttons = 0;
        }
        break;
    }
}

static void SaveMenu_SelectSlot(MenuEvent *o) {
    CardFiles buf = { 0 };
    s32 i;
    s32 fl;

    if (SaveSys_GetCurCardKind() != 0) {
        MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
        o->dialog = 1;
        save_menu_slot_bss_004A0FF0.unk_4 = 0;
        save_menu_slot_bss_004A0FF0.unk_10 = 0;
        save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
    }
    save_menu_slot_bss_004A0FF0.flags.f.b1 = 1;
    fl = o->buttons;
    if (fl & 0x10) {
        save_menu_slot_bss_004A0FF0.slot--;
        Snd_PlaySe(0x66, o->se_volume);
        if (save_menu_slot_bss_004A0FF0.slot < 0) {
            save_menu_slot_bss_004A0FF0.scroll_time = 10.0f;
            save_menu_slot_bss_004A0FF0.scroll = 1;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        }
    } else if (fl & 0x40) {
        save_menu_slot_bss_004A0FF0.slot++;
        Snd_PlaySe(0x66, o->se_volume);
        if (save_menu_slot_bss_004A0FF0.slot > 6) {
            save_menu_slot_bss_004A0FF0.scroll_time = 10.0f;
            save_menu_slot_bss_004A0FF0.scroll = 3;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        }
    } else if (fl & 0x2000) {
        SaveSys_GetFileStates(&buf);
        i = save_menu_slot_bss_004A0FF0.slot;
        if (buf.slots[i] != 1 || card_options[SaveSys_GetPort()].slots[i].location == 0 ||
                Save_GetSlotInfo(0)[save_menu_slot_bss_004A0FF0.slot] != 0) {
            Snd_PlaySe(0x6B, o->se_volume);
        } else {
            Snd_PlaySe(0x67, o->se_volume);
            MenuDialog_Init(
                    &save_menu_slot_bss_004A0FC0, 0x71, 3, SaveMenu_ConfirmOverwrite, 0, 1.0f);
            MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
            o->dialog = 1;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        }
    } else if (fl & 0x4000) {
        o->menu = MenuStack_Pop();
        o->buttons = 0;
        o->event = 0x1A;
        Snd_PlaySe(0x69, o->se_volume);
    }
}

static void SaveMenu_ConfirmOverwrite(MenuEvent *o) {
    if (SaveSys_GetCurCardKind() != 0) {
        MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
        o->dialog = 1;
        save_menu_slot_bss_004A0FF0.unk_4 = 0;
        save_menu_slot_bss_004A0FF0.unk_10 = 0;
        save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
    }
    if (o->buttons & 0x2000) {
        MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x6B, 0, SaveMenu_Save, 0, 1.0f);
        MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
        o->dialog = 1;
        save_menu_slot_bss_004A0FF0.unk_4 = 0;
        save_menu_slot_bss_004A0FF0.step = 0;
        save_menu_slot_bss_004A0FF0.unk_10 = 0;
        save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        Snd_PlaySe(0x67, o->se_volume);
    }
    if (o->buttons & 0x4000) {
        save_menu_slot_bss_004A0FF0.flags.f.b0 = 1;
        o->dialog = 2;
        Snd_PlaySe(0x68, o->se_volume);
    }
}

static inline s32 diff(PlayerSummary *a, PlayerSummary *b) {
    if (a->hp != b->hp || a->mp != b->mp || a->hp_max != b->hp_max || a->mp_max != b->mp_max ||
            a->new_game_plus != b->new_game_plus || a->cunes != b->cunes ||
            a->location != b->location) {
        return 1;
    }
    return 0;
}

static void SaveMenu_Save(MenuEvent *o) {
    CardFiles buf = { 0 };
    SaveData *s1;
    SaveOptions *s0;
    s32 st;

    SaveSys_GetPort();
    s1 = (SaveData *)Menu_GetStateBuf(0);
    s0 = (SaveOptions *)Menu_GetStateBuf(1);
    if (SaveSys_GetCurCardKind() != 0) {
        MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
        o->dialog = 1;
        save_menu_slot_bss_004A0FF0.unk_4 = 0;
        save_menu_slot_bss_004A0FF0.unk_10 = 0;
        save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
    }
    save_menu_slot_bss_004A0FF0.flags.f.b1 = 0;
    switch (save_menu_slot_bss_004A0FF0.step) {
    case 0:
        if (!SaveSys_StartScan(0, 0)) {
            save_menu_slot_bss_004A0FF0.step++;
        }
        break;
    case 1:
        SaveSys_GetRequest(&st);
        if (st == 0) {
            save_menu_slot_bss_004A0FF0.step++;
        }
        if (st == 1) {
            MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
            MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
            o->dialog = 1;
            save_menu_slot_bss_004A0FF0.unk_4 = 0;
            save_menu_slot_bss_004A0FF0.unk_10 = 0;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        }
        break;
    case 2:
        SaveSys_GetFileStates(&buf);
        switch (buf.slots[save_menu_slot_bss_004A0FF0.slot]) {
        case 2:
            MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x6C, 2, SaveMenu_ConfirmLoad, 0, 1.0f);
            MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
            o->dialog = 1;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
            return;
        case 0:
            break;
        case 1:
            break;
        }
        if (buf.sys[3] == 1) {
            if (!SaveSys_StartReadFile(-1, s0, 0xF0)) {
                save_menu_slot_bss_004A0FF0.step++;
            }
        } else {
            save_menu_slot_bss_004A0FF0.step++;
            save_menu_slot_bss_004A0FF0.step++;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&st);
        } while (st == 2);
        if (st == 0) {
            save_menu_slot_bss_004A0FF0.step++;
        }
        if (st == 1) {
            MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
            MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
            o->dialog = 1;
            save_menu_slot_bss_004A0FF0.unk_4 = 0;
            save_menu_slot_bss_004A0FF0.unk_10 = 0;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        }
        break;
    case 4:
        if (!SaveSys_StartReadFile(save_menu_slot_bss_004A0FF0.slot, s1, 0x7C20)) {
            save_menu_slot_bss_004A0FF0.step++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&st);
        } while (st == 2);
        if (st == 0) {
            if (diff(&s0->slots[save_menu_slot_bss_004A0FF0.slot], &s1->player.summary)) {
                MenuDialog_Init(
                        &save_menu_slot_bss_004A0FC0, 0x6C, 2, SaveMenu_ConfirmLoad, 0, 1.0f);
                MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
                o->dialog = 1;
                save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
            } else {
                MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x6D, 2, SaveMenu_Exit, 0, 1.0f);
                MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
                o->dialog = 1;
            }
        }
        if (st == 1) {
            MenuDialog_Init(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
            MenuDialog_Open(&save_menu_slot_bss_004A0FC0);
            o->dialog = 1;
            save_menu_slot_bss_004A0FF0.unk_4 = 0;
            save_menu_slot_bss_004A0FF0.unk_10 = 0;
            save_menu_slot_bss_004A0FF0.flags.f.b0 = 0;
        }
        break;
    }
}

void MenuProc_BackOnCancel(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        o->dialog = 2;
        o->menu = MenuStack_Pop();
        o->buttons = 0;
        o->event = 0x1A;
        Snd_PlaySe(0x67, o->se_volume);
    }
}

/* .data */
SlotRows save_menu_slot_data_001F2A30 = { -1, 0, 0, 0, 0, 0, 0, 0 };
