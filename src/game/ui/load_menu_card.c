#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "game/sound.h"

static void LoadMenu_CheckCardB(MenuEvent *o);

void LoadMenu_LoadB(MenuEvent *ev) {
    s32 r = 0;
    CardFiles buf = { 0 };
    s32 idx;
    s32 st;
    s32 done;

    idx = SaveSys_GetPort();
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
    if (done) {
        return;
    }
    switch (load_menu_bss_004A1180.step) {
    case 0:
        if (SaveSys_StartScan(0, 0) == 0) {
            Save_BuildOptions(&card_options[idx]);
            memset(Save_GetSlotInfo(0), 0, 8);
            load_menu_bss_004A1180.step++;
        }
        break;
    case 1:
        SaveSys_GetRequest(&r);
        if (r == 0) {
            load_menu_bss_004A1180.step++;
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
    case 2:
        SaveSys_GetFileStates(&buf);
        if (!((buf.sys[0] != 0) | (buf.sys[1] != 0) | (buf.sys[2] != 0) | (buf.sys[3] != 0) |
                    (buf.slots[0] != 0) | (buf.slots[1] != 0) | (buf.slots[2] != 0) |
                    (buf.slots[3] != 0) | (buf.slots[4] != 0) | (buf.slots[5] != 0) |
                    (buf.slots[6] != 0)) &&
                SaveSys_GetCurFreeClusters() < 0x6F) {
            MenuDialog_Init(&load_menu_bss_004A1150, idx + 0x85, 2, LoadMenu_CheckCardB, 0, 0.9f);
            load_menu_bss_004A1150.y = -20.0f;
            MenuDialog_Open(&load_menu_bss_004A1150);
            load_menu_bss_004A1180.unk_4 = 0;
            load_menu_bss_004A1180.step = 0;
        } else if (buf.sys[3] == 1) {
            if (SaveSys_StartReadFile(-1, &card_options[idx], sizeof(SaveOptions)) != -1) {
                load_menu_bss_004A1180.step++;
            } else {
                load_menu_bss_004A1180.step = 0;
            }
        } else {
            load_menu_bss_004A1180.unk_4 = 0;
            load_menu_bss_004A1180.step = 0;
            load_menu_bss_004A1180.alpha = 128.0f;
            MenuStack_Push(10);
            ev->menu = 12;
            ev->buttons = 0;
            ev->event = 0x1A;
            ev->dialog = 2;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&r);
        } while (r == 2);
        if (r == 0) {
            load_menu_bss_004A1180.step++;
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
    case 4:
        SaveSys_GetFileStates(&buf);
        if (buf.slots[7] == 1) {
            if (SaveSys_StartReadFile(7, Save_GetSlotInfo(0), 8) != -1) {
                load_menu_bss_004A1180.step++;
            } else {
                load_menu_bss_004A1180.step = 0;
            }
        } else {
            load_menu_bss_004A1180.step++;
            load_menu_bss_004A1180.step++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&r);
        } while (r == 2);
        if (r == 0) {
            load_menu_bss_004A1180.step++;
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
    case 6:
        load_menu_bss_004A1180.step++;
        load_menu_bss_004A1180.alpha = 128.0f;
        load_menu_bss_004A1180.unk_4 = 0;
        MenuStack_Push(10);
        ev->menu = 12;
        ev->buttons = 0;
        ev->event = 0x1A;
        ev->dialog = 2;
        break;
    case 7:
        if (ev->event == 0x1E) {
            load_menu_bss_004A1180.step = 0;
        }
        break;
    }
}

void LoadMenu_BackB(MenuEvent *a) {
    s32 f = a->buttons;

    if (f & 0x2000) {
        a->menu = MenuStack_Pop();
        a->buttons = 0;
        a->event = 0x1A;
        load_menu_bss_004A1180.alpha = 128.0f;
        a->dialog = 2;
        Snd_PlaySe(0x69, a->se_volume);
    } else if (f & 0x4000) {
        a->dialog = 2;
        Snd_PlaySe(0x68, a->se_volume);
    }
}

static void LoadMenu_CheckCardB(MenuEvent *o) {
    s32 st;
    s32 r;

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
        o->dialog = 2;
    }
}

void LoadMenu_RetryB(MenuEvent *ev) {
    LoadMenu_UpdateCardFlags(0, &load_menu_bss_004A1180.card[0].flags);
    LoadMenu_UpdateCardFlags(1, &load_menu_bss_004A1180.card[1].flags);
    if (ev->buttons & 0x2000) {
        ev->dialog = 2;
        Snd_PlaySe(0x67, ev->se_volume);
    }
}

void LoadMenu_UpdateCardFlags(s32 port, Flags8 *f) {
    switch (SaveSys_GetCardKind(port)) {
    case 0:
        f->f.b0 = 1;
        f->f.b1 = 1;
        f->f.b2 = 1;
        break;
    case 1:
        f->f.b0 = 0;
        f->f.b1 = 0;
        f->f.b2 = 0;
        break;
    case 2:
        f->f.b0 = 1;
        f->f.b1 = 0;
        f->f.b2 = 0;
        break;
    case 3:
        break;
    }
}
