#include "game/player.h"
#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/sound.h"
#include "game/math.h"

Mtx2 load_menu_data_001F2DA0 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
CardMenuState load_menu_bss_004A1180;
MenuDialog load_menu_bss_004A1150;
SlotMenuState load_menu_bss_004A1120;
MenuDialog load_menu_dialog;
s32 load_menu_sbss_00202140;
f32 load_menu_draw_sbss_0020213C;

void LoadMenu_DrawList(MenuEvent *o) {
    f32 x;
    f32 y;
    UiColor z;
    s32 tbl[5] = { -1, 0, 0, 0, 0 };
    UiElem ob;
    UiList *l;
    UiSpriteGroup *t;
    s32 off;
    u32 j;
    s32 i;
    s32 n;
    s32 v;

    l = MenuLayout_Get(4)->lists[1];
    t = MenuLayout_GetGroups(4);
    Menu_ShowSwingLists(8);
    Ui_FlushSprites();
    if (o->event == 0x16) {
        load_menu_bss_004A1120.alpha += 8.0f;
    }
    Ui_SetAlphaClamped((s32)load_menu_bss_004A1120.alpha);
    switch (load_menu_bss_004A1120.scroll) {
    case 1:
        load_menu_draw_sbss_0020213C = Approachf(load_menu_draw_sbss_0020213C, 2.0f, 2.0f);
        if (load_menu_bss_004A1120.scroll_time < 0.0f) {
            load_menu_bss_004A1120.scroll_time = 10.0f;
            load_menu_bss_004A1120.scroll = 10;
            load_menu_bss_004A1120.slot = 6;
            load_menu_draw_sbss_0020213C = 15.0f;
        } else {
            load_menu_bss_004A1120.scroll_time -= 1.0f;
        }
        break;
    case 3:
        load_menu_draw_sbss_0020213C = Approachf(load_menu_draw_sbss_0020213C, 13.0f, 2.0f);
        if (load_menu_bss_004A1120.scroll_time < 0.0f) {
            load_menu_bss_004A1120.scroll_time = 10.0f;
            load_menu_draw_sbss_0020213C = 0.0f;
            load_menu_bss_004A1120.scroll = 10;
            load_menu_bss_004A1120.slot = 0;
        } else {
            load_menu_bss_004A1120.scroll_time -= 1.0f;
        }
        break;
    case 10:
        load_menu_draw_sbss_0020213C =
                Approachf(load_menu_draw_sbss_0020213C, load_menu_bss_004A1120.slot + 4, 5.0f);
        if (load_menu_bss_004A1120.scroll_time < 0.0f) {
            load_menu_bss_004A1120.scroll = 0;
            load_menu_bss_004A1120.flags.f.b0 = 1;
        } else {
            load_menu_bss_004A1120.scroll_time -= 1.0f;
        }
        break;
    default:
        load_menu_draw_sbss_0020213C =
                load_menu_draw_sbss_0020213C -
                (load_menu_draw_sbss_0020213C - (f32)(load_menu_bss_004A1120.slot + 4)) / 4.0f;
        break;
    }
    n = (s32)load_menu_draw_sbss_0020213C;
    for (i = 0; i < 5; i++) {
        v = n - 5;
        if (v >= 0 && v < 7) {
            tbl[i] = v;
        } else {
            tbl[i] = -1;
        }
        n++;
    }
    j = 0;
    if (j < l->count) {
        off = 0;
        do {
            {
                u32 k;

                ob = *(UiElem *)((u8 *)l->elems + off);
                LoadMenu_LerpLayout(&x, &y, &z.c.r, load_menu_draw_sbss_0020213C + (f32)(s32)j);
                ob.x = x;
                ob.y = y;
                ob.color = z;
                if (tbl[k = ((s32)load_menu_draw_sbss_0020213C + j) % l->count] != -1) {
                    Ui_DrawList(&ob, &t[ob.group], LoadMenu_DrawSlotInfo, tbl[k]);
                }
            }
            j++;
            off += 0x40;
        } while (j < l->count);
    }
    Ui_DrawScrollFrameEx(
            o->menu == 0xC, load_menu_bss_004A1120.flags.f.b1, 1, 7, load_menu_bss_004A1120.slot);
    Text_DrawGlyphs(0);
    Ui_SetAlphaClamped(0x80);
}

static void LoadMenu_SelectSlot(MenuEvent *o);
static void LoadMenu_CheckCard(MenuEvent *o, s32 a1);
static void LoadMenu_ConfirmLoad(MenuEvent *o);
static void LoadMenu_Load(MenuEvent *o);
static void LoadMenu_Back(MenuEvent *o);
static void LoadMenu_Retry(MenuEvent *o);
static void LoadMenu_DrawSlot(UiSpriteDraw *o, s32 idx, u32 kind);
static void LoadMenu_SelectDevice(MenuEvent *o);
static void LoadMenu_WaitCard(MenuEvent *ev);

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */

void LoadMenu_DrawSlotInfo(UiSpriteDraw *o, s32 unused, u32 kind, s32 idx) {
    Mtx2 s;
    UiColor col;
    PlayerSummary *e;
    s32 c;
    s32 f;

    s = load_menu_data_001F2DA0;
    e = &card_options[SaveSys_GetPort()].slots[idx];
    c = Save_GetSlotInfo(0)[idx];
    {
        s8 buf[0x100] = { 0 };
        CardFiles b = { 0 };

        SaveSys_GetFileStates(&b);
        col.w = 0x80808080;
        col.b[3] = o->color.b[3] * 2;
        if (kind < 2000) {
            s.x = o->x;
            s.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, kind);
            return;
        }
        f = e->location;
        if (f != 0 && c == 0) {
            switch (kind) {
            case 2001:
                break;
            case 2002:
                if (e->new_game_plus) {
                    col.b[0] = 0x20;
                    col.b[1] = 0x20;
                }
                sprintf(buf, "SAVEDATA%d", idx + 1);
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
                Text_Draw(o->left, o->top, DbMap_GetLocationName((u8)f / 10), 0, col, 0.9f);
                break;
            }
        } else {
            switch (kind) {
            case 2001:
                break;
            case 2002:
                if (b.slots[idx] == 2 || b.sys[3] == 2 || c != 0) {
                    col.w = 0x80404080;
                    col.b[3] = o->color.b[3] * 2;
                    Text_Draw(o->left, o->top, Msg_GetText(0x69), 0, col, 1.0f);
                } else {
                    Text_Draw(o->left, o->top, " EMPTY ", 0, col, 1.0f);
                }
                break;
            case 2005:
                Text_Draw(o->left, o->top, "----", 0, col, 0.9f);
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
}

void LoadMenu_LerpLayout(f32 *a0, f32 *a1, u8 *a2, f32 t) {
    s32 i;
    UiList *tb;
    UiElem a;
    UiElem b;
    f32 f;
    f32 g;
    f32 x;
    f32 y;

    i = (s32)t;
    tb = MenuLayout_Get(4)->lists[1];
    a = tb->elems[i % tb->count];
    b = tb->elems[(i + 1) % tb->count];
    f = t - (f32)i;
    g = 1.0f - f;
    *a0 = a.x * f + b.x * g;
    *a1 = a.y * f + b.y * g;
    x = u2f(a.color.b[0]);
    y = u2f(b.color.b[0]);
    a2[0] = (s32)(x * f + y * g);
    x = u2f(a.color.b[1]);
    y = u2f(b.color.b[1]);
    a2[1] = (s32)(x * f + y * g);
    x = u2f(a.color.b[2]);
    y = u2f(b.color.b[2]);
    a2[2] = (s32)(x * f + y * g);
    x = u2f(a.color.b[3]);
    y = u2f(b.color.b[3]);
    a2[3] = (s32)(x * f + y * g);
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

void LoadMenu_HandleEvent(MenuEvent *ev) {
    switch (ev->event) {
    case 25:
        load_menu_draw_sbss_0020213C = 0.0f;
        load_menu_bss_004A1120.slot = Menu_GetCursor(SaveSys_GetPort());
        load_menu_bss_004A1120.alpha = 0.0f;
        load_menu_draw_sbss_0020213C = load_menu_bss_004A1120.slot + 1;
        load_menu_bss_004A1120.flags.f.b0 = 1;
        break;
    case 22:
        if (load_menu_bss_004A1120.flags.f.b0) {
            LoadMenu_SelectSlot(ev);
            ev->buttons = 0;
        }
        break;
    }
}

static void LoadMenu_SelectSlot(MenuEvent *o) {
    CardFiles buf = { 0 };
    s32 fl;
    s32 c;
    s32 k;

    LoadMenu_CheckCard(o, 0);
    load_menu_bss_004A1120.flags.f.b1 = 1;
    fl = o->buttons;
    if (fl & 0x10) {
        load_menu_bss_004A1120.slot--;
        Snd_PlaySe(0x66, o->se_volume);
        if (load_menu_bss_004A1120.slot < 0) {
            load_menu_bss_004A1120.scroll_time = 10.0f;
            load_menu_bss_004A1120.scroll = 1;
            load_menu_bss_004A1120.flags.f.b0 = 0;
        }
    } else if (fl & 0x40) {
        load_menu_bss_004A1120.slot++;
        Snd_PlaySe(0x66, o->se_volume);
        if (load_menu_bss_004A1120.slot > 6) {
            load_menu_bss_004A1120.scroll_time = 10.0f;
            load_menu_bss_004A1120.scroll = 3;
            load_menu_bss_004A1120.flags.f.b0 = 0;
        }
    } else if (fl & 0x2000) {
        Snd_PlaySe(0x67, o->se_volume);
        SaveSys_GetFileStates(&buf);
        switch (buf.slots[load_menu_bss_004A1120.slot]) {
        case 2:
            if ((buf.sys[0] == 1) & (buf.sys[1] == 1) & (buf.sys[2] == 1) & (buf.sys[3] == 1)) {
                c = (u32)SaveSys_GetCurFreeClusters() < 0x24;
                k = 0x89;
            } else {
                c = SaveSys_GetCurFreeClusters() < 0x6F;
                k = 0x7C;
            }
            if (c) {
                MenuDialog_Init(&load_menu_dialog, k, 2, LoadMenu_Retry, 0, 1.0f);
                MenuDialog_Open(&load_menu_dialog);
                o->dialog = 1;
                load_menu_bss_004A1120.flags.f.b0 = 0;
                break;
            }
        case 1:
            MenuDialog_Init(&load_menu_dialog, 0x72, 3, LoadMenu_ConfirmLoad, 0, 1.0f);
            MenuDialog_Open(&load_menu_dialog);
            o->dialog = 1;
            load_menu_bss_004A1120.flags.f.b0 = 0;
            break;
        case 0:
            if ((buf.sys[0] == 1) & (buf.sys[1] == 1) & (buf.sys[2] == 1) & (buf.sys[3] == 1)) {
                c = (u32)SaveSys_GetCurFreeClusters() < 0x24;
                k = 0x89;
            } else {
                c = SaveSys_GetCurFreeClusters() < 0x6F;
                k = 0x7C;
            }
            if (c) {
                MenuDialog_Init(&load_menu_dialog, k, 2, LoadMenu_Retry, 0, 0.9f);
                MenuDialog_Open(&load_menu_dialog);
                o->dialog = 1;
                load_menu_bss_004A1120.flags.f.b0 = 0;
            } else if (Save_GetSlotInfo(0)[load_menu_bss_004A1120.slot]) {
                MenuDialog_Init(&load_menu_dialog, 0x72, 3, LoadMenu_ConfirmLoad, 0, 1.0f);
                MenuDialog_Open(&load_menu_dialog);
                o->dialog = 1;
                load_menu_bss_004A1120.flags.f.b0 = 0;
            } else {
                MenuDialog_Init(&load_menu_dialog, 0x73, 3, LoadMenu_ConfirmLoad, 0, 1.0f);
                MenuDialog_Open(&load_menu_dialog);
                o->dialog = 1;
                load_menu_bss_004A1120.flags.f.b0 = 0;
            }
            break;
        }
    } else if (fl & 0x4000) {
        o->menu = MenuStack_Pop();
        o->buttons = 0;
        o->event = 0x1A;
        Snd_PlaySe(0x69, o->se_volume);
    }
}

static void LoadMenu_CheckCard(MenuEvent *o, s32 a1) {
    s32 k;

    k = 0;
    if (SaveSys_GetCurCardKind() != 0) {
        if (a1 == 0) {
            k = 0x79;
        } else if (a1 == 1) {
            k = 0x7B;
        }
        MenuDialog_Init(&load_menu_dialog, k, 2, LoadMenu_Back, 0, 1.0f);
        MenuDialog_Open(&load_menu_dialog);
        o->dialog = 1;
        load_menu_bss_004A1120.unk_4 = 0;
        load_menu_bss_004A1120.unk_10 = 0;
        load_menu_bss_004A1120.flags.f.b0 = 0;
    }
}

static void LoadMenu_ConfirmLoad(MenuEvent *o) {
    LoadMenu_CheckCard(o, 0);
    if (o->buttons & 0x2000) {
        MenuDialog_Init(&load_menu_dialog, 0x6E, 0, LoadMenu_Load, 0, 1.0f);
        MenuDialog_Open(&load_menu_dialog);
        o->dialog = 1;
        load_menu_bss_004A1120.unk_4 = 0;
        load_menu_bss_004A1120.step = 0;
        load_menu_bss_004A1120.unk_10 = 0;
        load_menu_bss_004A1120.flags.f.b0 = 0;
        Snd_PlaySe(0x67, o->se_volume);
    } else if (o->buttons & 0x4000) {
        load_menu_bss_004A1120.flags.f.b0 = 1;
        o->dialog = 2;
        Snd_PlaySe(0x68, o->se_volume);
    }
}

static inline void start(MenuEvent *o, s32 s) {
    if (s == 1) {
        MenuDialog_Init(&load_menu_dialog, 0x7B, 2, LoadMenu_Back, 0, 1.0f);
        MenuDialog_Open(&load_menu_dialog);
        o->dialog = 1;
        load_menu_bss_004A1120.unk_4 = 0;
        load_menu_bss_004A1120.unk_10 = 0;
        load_menu_bss_004A1120.flags.f.b0 = 0;
    }
}

static inline void ok(MenuEvent *o) {
    MenuDialog_Init(&load_menu_dialog, 0x6F, 2, LoadMenu_Retry, 0, 1.0f);
    MenuDialog_Open(&load_menu_dialog);
    o->dialog = 1;
}

static void LoadMenu_Load(MenuEvent *o) {
    s32 n;
    s32 s;
    PlayerData *src;

    n = SaveSys_GetPort();
    LoadMenu_CheckCard(o, 1);
    load_menu_bss_004A1120.flags.f.b1 = 0;
    switch (load_menu_bss_004A1120.step) {
    case 0:
        if (SaveSys_StartScan(0, 0) == 0) {
            load_menu_bss_004A1120.step++;
        }
        break;
    case 1:
        SaveSys_GetRequest(&s);
        if (s == 0) {
            load_menu_bss_004A1120.step++;
        }
        start(o, s);
        break;
    case 2:
        Save_GetSlotInfo(0)[load_menu_bss_004A1120.slot] = 1;
        if (SaveSys_StartWriteFile(7, Save_GetSlotInfo(0), 8) == 0) {
            load_menu_bss_004A1120.step++;
            break;
        }
        ok(o);
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&s);
        } while (s == 2);
        if (s == 0) {
            load_menu_bss_004A1120.step++;
        }
        start(o, s);
        break;
    case 4:
        Save_WriteOptions();
        Save_StoreGame();
        if (SaveSys_StartWriteFile(load_menu_bss_004A1120.slot, Save_GetData(), sizeof(SaveData)) ==
                0) {
            load_menu_bss_004A1120.step++;
            break;
        }
        ok(o);
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&s);
        } while (s == 2);
        if (s == 0) {
            load_menu_bss_004A1120.step++;
        }
        start(o, s);
        break;
    case 6:
        Option_Store(&card_options[n].options);
        src = PlayerData_Get();
        card_options[n].slots[load_menu_bss_004A1120.slot] = src->summary;
        if (SaveSys_StartWriteFile(-1, &card_options[n], sizeof(SaveOptions)) == 0) {
            load_menu_bss_004A1120.step++;
            break;
        }
        ok(o);
        break;
    case 7:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&s);
        } while (s == 2);
        if (s == 0) {
            load_menu_bss_004A1120.step++;
        }
        start(o, s);
        break;
    case 8:
        Save_GetSlotInfo(0)[load_menu_bss_004A1120.slot] = 0;
        if (SaveSys_StartWriteFile(7, Save_GetSlotInfo(0), 8) == 0) {
            load_menu_bss_004A1120.step++;
            break;
        }
        ok(o);
        break;
    case 9:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&s);
        } while (s == 2);
        if (s == 0) {
            MenuDialog_Init(&load_menu_dialog, 0x70, 2, LoadMenu_Retry, 0, 1.0f);
            MenuDialog_Open(&load_menu_dialog);
            o->dialog = 1;
            Menu_SetCursor(SaveSys_GetPort(), load_menu_bss_004A1120.slot);
        }
        start(o, s);
        break;
    }
}

static void LoadMenu_Back(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        o->dialog = 2;
        o->menu = MenuStack_Pop();
        o->buttons = 0;
        o->event = 0x1A;
        Snd_PlaySe(0x67, o->se_volume);
    }
}

static void LoadMenu_Retry(MenuEvent *o) {
    LoadMenu_CheckCard(o, 0);
    if (o->buttons & 0x2000) {
        o->dialog = 2;
        load_menu_bss_004A1120.flags.f.b0 = 1;
        Snd_PlaySe(0x67, o->se_volume);
    }
}

void LoadMenu_SetFromTitle(int v) {
    load_menu_sbss_00202140 = v != 0;
    load_menu_bss_004A1180.flags.f.b1 = 1;
}

void LoadMenu_DrawFrame(MenuEvent *o) {
    u32 i;
    UiList *l;
    UiSpriteGroup *b;

    l = *(UiList **)MenuLayout_Get(4);
    b = MenuLayout_GetGroups(4);
    if (o->menu == 10) {
        load_menu_bss_004A1180.alpha += 16.0f;
    } else {
        load_menu_bss_004A1180.alpha -= 16.0f;
    }
    Ui_SetAlphaClamped(load_menu_bss_004A1180.alpha);
    for (i = 0; i < l->count; i++) {
        Ui_DrawList(&l->elems[i], &b[l->elems[i].group], LoadMenu_DrawSlot,
                load_menu_bss_004A1180.port);
    }
    Text_DrawGlyphs(0);
    Ui_FlushSprites();
    Ui_SetAlphaClamped(0x80);
}

void LoadMenu_Open(MenuEvent *o) {
    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    switch (o->event) {
    case 0x19:
        load_menu_bss_004A1180.phase = 0.0f;
        load_menu_bss_004A1180.alpha = 0;
        load_menu_bss_004A1180.unk_4 = 0;
        load_menu_bss_004A1180.port = SaveSys_GetPort();
        if (load_menu_sbss_00202140 != 0 && load_menu_bss_004A1180.flags.f.b1) {
            MenuDialog_Init(&load_menu_bss_004A1150, 0x2E, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuDialog_Open(&load_menu_bss_004A1150);
            o->dialog = 1;
            o->modal = 1;
            load_menu_bss_004A1180.flags.f.b1 = 0;
        }
        break;
    case 0x16:
        LoadMenu_SelectDevice(o);
        load_menu_bss_004A1180.phase += 0.1f;
        o->buttons = 0;
        break;
    }
}

static void LoadMenu_DrawSlot(UiSpriteDraw *o, s32 idx, u32 kind) {
    f32 *py;
    f32 *px;
    UiSprite *e;
    f32 f;
    Mtx2 s = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor col;

    if (kind < 500) {
        s.x = o->x;
        s.y = o->y;
        Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, kind);
        return;
    }
    switch (kind) {
    case 500:
        if (idx == load_menu_bss_004A1180.port) {
            o->color.b[0] = (s32)(64.0f + fabsf(64.0f * sinf(load_menu_bss_004A1180.phase)));
            o->color.b[1] = (s32)(64.0f + fabsf(64.0f * sinf(load_menu_bss_004A1180.phase)));
            o->color.b[2] = (s32)(64.0f + fabsf(64.0f * sinf(load_menu_bss_004A1180.phase)));
        } else {
            o->color.b[0] = 0x40;
            o->color.b[1] = 0x40;
            o->color.b[2] = 0x40;
            o->color.b[3] = 0x40;
        }
        if (load_menu_bss_004A1180.card[idx].flags.f.b0) {
            s.x = o->x;
            s.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, kind);
        }
        break;
    case 0x226:
        e = MenuLayout_GetGroups(0)[21].sprites;
        px = &s.x;
        py = &s.y;
        col.w = 0x30808080;
        s.m[0] = 1.0f;
        s.m[3] = 1.0f;
        *px = o->left;
        *py = o->top;
        col.w = (idx == load_menu_bss_004A1180.port) ? 0x40808000 : 0x30808080;
        Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, kind);
        {
            s8 buf[16] = { 0 };

            col.w = 0x80808080;
            f = load_menu_bss_004A1180.alpha;
            if (f <= 0.0f) {
                col.b[3] = 0;
            } else if (f < 128.0f) {
                col.b[3] = col.b[3] * (s32)f / 128.0f;
            }
            sprintf(buf, "SLOT %d", idx + 1);
            Text_Draw(8.0f + *px, 4.0f + *py, buf, 0, col, 1.0f);
        }
        break;
    }
}

static void LoadMenu_SelectDevice(MenuEvent *o) {
    s32 fl;

    fl = o->buttons;
    if (fl & 0x80) {
        load_menu_bss_004A1180.port--;
        if (load_menu_bss_004A1180.port < 0) {
            load_menu_bss_004A1180.port = 1;
        }
        load_menu_bss_004A1180.phase = 0.0f;
        Snd_PlaySe(0x66, o->se_volume);
    } else if (fl & 0x20) {
        load_menu_bss_004A1180.port++;
        if (load_menu_bss_004A1180.port > 1) {
            load_menu_bss_004A1180.port = 0;
        }
        load_menu_bss_004A1180.phase = 0.0f;
        Snd_PlaySe(0x66, o->se_volume);
    } else if (fl & 0x2000) {
        if (load_menu_bss_004A1180.card[load_menu_bss_004A1180.port].flags.f.b0) {
            SaveSys_SetPort(load_menu_bss_004A1180.port);
            if (load_menu_bss_004A1180.card[load_menu_bss_004A1180.port].flags.f.b1) {
                MenuDialog_Init(&load_menu_bss_004A1150, 0x7A, 0, LoadMenu_LoadB, 0, 1.0f);
                MenuDialog_Open(&load_menu_bss_004A1150);
                load_menu_bss_004A1180.step = 0;
                o->dialog = 1;
                o->modal = 1;
            } else {
                MenuDialog_Init(&load_menu_bss_004A1150, 0x76, 3, LoadMenu_WaitCard, 0, 1.0f);
                MenuDialog_Open(&load_menu_bss_004A1150);
                load_menu_bss_004A1180.step = 0;
                o->dialog = 1;
                o->modal = 1;
            }
        } else {
            MenuDialog_Init(&load_menu_bss_004A1150, load_menu_bss_004A1180.port + 0x81, 2,
                    LoadMenu_RetryB, 0, 1.0f);
            MenuDialog_Open(&load_menu_bss_004A1150);
            o->dialog = 1;
            o->modal = 1;
        }
        Snd_PlaySe(0x67, o->se_volume);
    } else if (fl & 0x4000) {
        if (load_menu_sbss_00202140 != 0) {
            MenuDialog_Init(&load_menu_bss_004A1150, 0x2D, 3, LoadMenu_BackB, 0, 1.0f);
            MenuDialog_Open(&load_menu_bss_004A1150);
            o->dialog = 1;
            o->modal = 1;
            Snd_PlaySe(0x67, o->se_volume);
        } else {
            Snd_PlaySe(0x69, o->se_volume);
            o->menu = MenuStack_Pop();
            o->buttons = 0;
            o->event = 0x1A;
            load_menu_bss_004A1180.alpha = 128.0f;
        }
    }
    o->buttons = 0;
}

static void LoadMenu_SelectSlotB(MenuEvent *o) {
    s32 idx;
    s32 st;
    s32 r;

    idx = SaveSys_GetPort();
    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    st = SaveSys_GetCurCardKind();
    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    if (st == 1) {
        MenuDialog_Init(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
        MenuDialog_Open(&load_menu_bss_004A1150);
        r = 1;
        o->dialog = 1;
        o->modal = 1;
        load_menu_bss_004A1180.unk_4 = 0;
        load_menu_bss_004A1180.step = 0;
    } else {
        r = 0;
    }
    if (r == 0 && (o->buttons & 0x2000)) {
        Save_BuildOptions(&card_options[idx]);
        memset(Save_GetSlotInfo(0), 0, 8);
        load_menu_bss_004A1180.unk_4 = 0;
        load_menu_bss_004A1180.alpha = 128.0f;
        load_menu_bss_004A1180.step = 0;
        MenuStack_Push(0xA);
        o->menu = 0xC;
        o->buttons = 0;
        o->event = 0x1A;
        o->dialog = 2;
        Snd_PlaySe(0x67, o->se_volume);
    }
}

static void LoadMenu_Format(MenuEvent *ev) {
    s32 r = 0;

    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    switch (load_menu_bss_004A1180.step) {
    case 0:
        load_menu_bss_004A1180.step++;
        break;
    case 1:
        if (SaveSys_StartFormat(load_menu_bss_004A1180.step) != -1) {
            load_menu_bss_004A1180.step++;
        }
        break;
    case 2:
        SaveSys_GetRequest(&r);
        if (r == 0) {
            MenuDialog_Init(&load_menu_bss_004A1150, 0x74, 2, LoadMenu_SelectSlotB, 0, 1.0f);
            MenuDialog_Open(&load_menu_bss_004A1150);
            load_menu_bss_004A1180.unk_4 = 0;
            load_menu_bss_004A1180.step = 0;
        }
        if (r == 1) {
            MenuDialog_Init(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuDialog_Open(&load_menu_bss_004A1150);
            ev->dialog = 1;
            ev->modal = 1;
            load_menu_bss_004A1180.unk_4 = 0;
            load_menu_bss_004A1180.step = 0;
        }
        break;
    }
}

static void LoadMenu_WaitCard(MenuEvent *ev) {
    s32 st;
    s32 done;
    s32 b;

    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    st = SaveSys_GetCurCardKind();
    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    if (st == 1) {
        MenuDialog_Init(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
        MenuDialog_Open(&load_menu_bss_004A1150);
        ev->dialog = 1;
        ev->modal = 1;
        load_menu_bss_004A1180.unk_4 = 0;
        load_menu_bss_004A1180.step = 0;
        done = 1;
    } else {
        done = 0;
    }
    if (done == 0) {
        b = ev->buttons;
        if (b & 0x2000) {
            MenuDialog_Init(&load_menu_bss_004A1150, 0x75, 0, LoadMenu_Format, 0, 1.0f);
            MenuDialog_Open(&load_menu_bss_004A1150);
            ev->dialog = 1;
            ev->modal = 1;
            Snd_PlaySe(0x67, ev->se_volume);
        } else if (b & 0x4000) {
            ev->dialog = 2;
            Snd_PlaySe(0x68, ev->se_volume);
        }
    }
}
