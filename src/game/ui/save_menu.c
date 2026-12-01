#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/sound.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 r : 6;
    u8 pad[3];
} E;

typedef struct {
    s32 sel;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    s32 x14;
    E e[2];
} M_SaveMenu_DrawSlot;

extern M_SaveMenu_DrawSlot option_bss_004A1050;
extern s32 option_bss_004A105C[];

static void SaveMenu_DrawSlot(UiSpriteDraw *o, s32 sel, u32 id);
static void SaveMenu_SelectDevice(MenuEvent *ev);
s32 MenuStack_Pop(void);

void SaveMenu_ConfirmLoad(MenuEvent *o) {
    if (SaveSys_IsCardReady() != 0) {
        MenuProc_Set(&save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuProc_Run(&save_menu_slot_bss_004A0FC0);
        o->unk_A = 1;
        save_menu_slot_bss_004A0FF4[0] = 0;
        save_menu_slot_bss_004A1000[0] = 0;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
    }
    if (o->buttons & 0x2000) {
        o->unk_A = 2;
        save_menu_slot_bss_004A1010[0].f.b0 = 1;
        Snd_PlaySe(0x67, o->se_volume);
    }
}

void SaveMenu_Exit(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        o->unk_A = 2;
        o->unk_14.f.b2 = 1;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
        Strm_SetFadeStep(-0x666);
        menu_proc_sbss_00202120[SaveSys_GetPort()] = save_menu_slot_bss_004A0FF0[0];
        Snd_PlaySe(0x67, o->se_volume);
    }
}

void SaveMenu_DrawFrame(MenuEvent *ev) {
    u32 i;
    UiList *l;
    UiSpriteGroup *base;

    l = MenuLayout_Get(4)->lists[0];
    base = MenuLayout_GetGroups(4);
    if (ev->event == 0x19) {
        option_bss_004A1050.e[0].b0 = 0;
        option_bss_004A1050.e[1].b0 = 0;
    }
    if (ev->unk_8 == 9) {
        option_bss_004A1050.xC += 16.0f;
    } else {
        option_bss_004A1050.xC -= 16.0f;
    }
    Ui_SetAlphaClamped(option_bss_004A1050.xC);
    for (i = 0; i < l->count; i++) {
        Ui_DrawList(
                &l->elems[i], &base[l->elems[i].group], SaveMenu_DrawSlot, option_bss_004A1050.sel);
    }
    Menu_DrawBackground(0);
    Ui_BeginSprites();
    Ui_SetAlphaClamped(0x80);
}

void SaveMenu_Open(MenuEvent *ev) {
    SaveMenu_UpdateCardFlags(0, option_bss_004A1068);
    SaveMenu_UpdateCardFlags(1, option_bss_004A106C);
    switch (ev->event) {
    case 25:
        option_bss_004A1060[0] = 0.0f;
        option_bss_004A105C[0] = 0;
        option_bss_004A1054[0] = 0;
        ((s32 *)&option_bss_004A1050)[0] = SaveSys_GetPort();
        break;
    case 22:
        SaveMenu_SelectDevice(ev);
        option_bss_004A1060[0] += 0.1f;
        ev->buttons = 0;
        break;
    }
}

static void SaveMenu_DrawSlot(UiSpriteDraw *o, s32 sel, u32 id) {
    Mtx2 t = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor col;
    UiSprite *p;

    if (id < 500) {
        t.x = o->x;
        t.y = o->y;
        Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &t, id);
        return;
    }
    switch (id) {
    case 500:
        if (sel == option_bss_004A1050.sel) {
            o->color.b[0] = (s32)(64.0f + fabsf(64.0f * sinf(option_bss_004A1050.x10)));
            o->color.b[1] = (s32)(64.0f + fabsf(64.0f * sinf(option_bss_004A1050.x10)));
            o->color.b[2] = (s32)(64.0f + fabsf(64.0f * sinf(option_bss_004A1050.x10)));
        } else {
            o->color.b[0] = 0x40;
            o->color.b[1] = 0x40;
            o->color.b[2] = 0x40;
            o->color.b[3] = 0x40;
        }
        if (option_bss_004A1050.e[sel].b0) {
            t.x = o->x;
            t.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &t, id);
        }
        break;
    case 0x226:
        p = MenuLayout_GetGroups(0)[21].sprites;
        col.w = 0x30808080;
        t.m[0] = 1.0f;
        t.m[3] = 1.0f;
        t.x = o->left;
        t.y = o->top;
        col.w = (sel == option_bss_004A1050.sel) ? 0x40808000 : 0x30808080;
        Ui_DrawSprite(p->tex, p->rect, p->uv.v, &col, &t, id);
        {
            s8 buf[16] = { 0 };

            col.w = 0x80808080;
            if (option_bss_004A1050.xC < 0.0f) {
                col.b[3] = 0;
            } else if (option_bss_004A1050.xC <= 128.0f) {
                col.b[3] = col.b[3] * (s32)option_bss_004A1050.xC / 128.0f;
            }
            sprintf(buf, "SLOT %d", sel + 1);
            Text_Draw(8.0f + t.x, 4.0f + t.y, buf, 0, col, 1.0f);
        }
        break;
    }
}

static void SaveMenu_SelectDevice(MenuEvent *ev) {
    s32 b;

    b = ev->buttons;
    if (b & 0x80) {
        option_bss_004A1050.sel--;
        if (option_bss_004A1050.sel < 0) {
            option_bss_004A1050.sel = 1;
        }
        option_bss_004A1050.x10 = 0;
        Snd_PlaySe(0x66, ev->se_volume);
    } else if (b & 0x20) {
        option_bss_004A1050.sel++;
        if (option_bss_004A1050.sel > 1) {
            option_bss_004A1050.sel = 0;
        }
        option_bss_004A1050.x10 = 0;
        Snd_PlaySe(0x66, ev->se_volume);
    } else if (b & 0x2000) {
        if (option_bss_004A1050.e[option_bss_004A1050.sel].b0) {
            SaveSys_SetPort(option_bss_004A1050.sel);
            if (option_bss_004A1050.e[option_bss_004A1050.sel].b1) {
                MenuProc_Set(&save_menu_bss_004A1020, 0x7A, 0, SaveMenu_Load, 0, 1.0f);
                MenuProc_Run(&save_menu_bss_004A1020);
                option_bss_004A1050.x8 = 0;
                ev->unk_A = 1;
                ev->unk_B = 1;
            } else {
                MenuProc_Set(&save_menu_bss_004A1020, 0x78, 2, SaveMenu_CheckCard, 0, 1.0f);
                MenuProc_Run(&save_menu_bss_004A1020);
                option_bss_004A1050.x8 = 0;
                ev->unk_A = 1;
                ev->unk_B = 1;
            }
        } else {
            MenuProc_Set(&save_menu_bss_004A1020, option_bss_004A1050.sel + 0x81, 2, SaveMenu_Retry,
                    0, 1.0f);
            MenuProc_Run(&save_menu_bss_004A1020);
            ev->unk_A = 1;
            ev->unk_B = 1;
        }
        Snd_PlaySe(0x67, ev->se_volume);
    } else if (b & 0x4000) {
        option_bss_004A1050.xC = 128.0f;
        ev->unk_8 = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = 0x1A;
        Snd_PlaySe(0x69, ev->se_volume);
    }
    ev->buttons = 0;
}

/* .rodata */

/* .bss */
MenuDialog save_menu_bss_004A1020;
