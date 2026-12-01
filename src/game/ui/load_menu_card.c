#include "m2c.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "game/sound.h"

extern f32 D_004A1168[];

static void LoadMenu_CheckCardB(MenuEvent *o);
s8 *Save_GetSlotInfo(s32);
s8 MenuStack_Pop(s32);

void LoadMenu_LoadB(MenuEvent *ev) {
    s32 r = 0;
    Word12 buf = { 0 };
    s32 idx;
    s32 st;
    s32 done;

    idx = SaveSys_GetPort();
    st = SaveSys_IsCardReady();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (st == 1) {
        MenuProc_Set(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
        MenuProc_Run(&load_menu_bss_004A1150);
        ev->unk_A = 1;
        ev->unk_B = 1;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1188[0] = 0;
        done = 1;
    } else {
        done = 0;
    }
    if (done) {
        return;
    }
    switch (load_menu_bss_004A1188[0]) {
    case 0:
        if (SaveSys_StartRead(0, 0) == 0) {
            Save_BuildOptions(&card_options_004A0900[idx]);
            memset(Save_GetSlotInfo(0), 0, 8);
            load_menu_bss_004A1188[0]++;
        }
        break;
    case 1:
        SaveSys_GetResult(&r);
        if (r == 0) {
            load_menu_bss_004A1188[0]++;
        }
        if (r == 1) {
            MenuProc_Set(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuProc_Run(&load_menu_bss_004A1150);
            ev->unk_A = 1;
            ev->unk_B = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    case 2:
        SaveSys_GetSlotCount(&buf);
        if (!((buf.v[0] != 0) | (buf.v[1] != 0) | (buf.v[2] != 0) | (buf.v[3] != 0) |
                    (buf.v[4] != 0) | (buf.v[5] != 0) | (buf.v[6] != 0) | (buf.v[7] != 0) |
                    (buf.v[8] != 0) | (buf.v[9] != 0) | (buf.v[10] != 0)) &&
                SaveSys_GetCurSlotState() < 0x6F) {
            MenuProc_Set(&load_menu_bss_004A1150, idx + 0x85, 2, LoadMenu_CheckCardB, 0, 0.9f);
            D_004A1168[0] = -20.0f;
            MenuProc_Run(&load_menu_bss_004A1150);
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        } else if (buf.v[3] == 1) {
            if (SaveSys_StartWrite(-1, &card_options_004A0900[idx], sizeof(SaveOptions)) != -1) {
                load_menu_bss_004A1188[0]++;
            } else {
                load_menu_bss_004A1188[0] = 0;
            }
        } else {
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
            load_menu_bss_004A118C[0] = 128.0f;
            MenuStack_Push(10);
            ev->unk_8 = 12;
            ev->buttons = 0;
            ev->event = 0x1A;
            ev->unk_A = 2;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&r);
        } while (r == 2);
        if (r == 0) {
            load_menu_bss_004A1188[0]++;
        }
        if (r == 1) {
            MenuProc_Set(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuProc_Run(&load_menu_bss_004A1150);
            ev->unk_A = 1;
            ev->unk_B = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    case 4:
        SaveSys_GetSlotCount(&buf);
        if (buf.v[11] == 1) {
            if (SaveSys_StartWrite(7, Save_GetSlotInfo(0), 8) != -1) {
                load_menu_bss_004A1188[0]++;
            } else {
                load_menu_bss_004A1188[0] = 0;
            }
        } else {
            load_menu_bss_004A1188[0]++;
            load_menu_bss_004A1188[0]++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&r);
        } while (r == 2);
        if (r == 0) {
            load_menu_bss_004A1188[0]++;
        }
        if (r == 1) {
            MenuProc_Set(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuProc_Run(&load_menu_bss_004A1150);
            ev->unk_A = 1;
            ev->unk_B = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    case 6:
        load_menu_bss_004A1188[0]++;
        load_menu_bss_004A118C[0] = 128.0f;
        load_menu_bss_004A1184[0] = 0;
        MenuStack_Push(10);
        ev->unk_8 = 12;
        ev->buttons = 0;
        ev->event = 0x1A;
        ev->unk_A = 2;
        break;
    case 7:
        if (ev->event == 0x1E) {
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    }
}

void LoadMenu_BackB(MenuEvent *a) {
    s32 f = a->buttons;

    if (f & 0x2000) {
        a->unk_8 = MenuStack_Pop(f);
        a->buttons = 0;
        a->event = 0x1A;
        load_menu_bss_004A118C[0] = 128.0f;
        a->unk_A = 2;
        Snd_PlaySe(0x69, a->se_volume);
    } else if (f & 0x4000) {
        a->unk_A = 2;
        Snd_PlaySe(0x68, a->se_volume);
    }
}

static void LoadMenu_CheckCardB(MenuEvent *o) {
    s32 st;
    s32 r;

    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    st = SaveSys_IsCardReady();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (st == 1) {
        MenuProc_Set(&load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
        MenuProc_Run(&load_menu_bss_004A1150);
        r = 1;
        o->unk_A = 1;
        o->unk_B = 1;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1188[0] = 0;
    } else {
        r = 0;
    }
    if (r == 0 && (o->buttons & 0x2000)) {
        o->unk_A = 2;
    }
}

void LoadMenu_RetryB(MenuEvent *ev) {
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (ev->buttons & 0x2000) {
        ev->unk_A = 2;
        Snd_PlaySe(0x67, ev->se_volume);
    }
}

void LoadMenu_UpdateCardFlags(s32 a, s32 *f_in) {
    Rec1e *f = (Rec1e *)f_in;

    switch (SaveSys_GetCardKind(a)) {
    case 0:
        f->b0 = 1;
        f->b1 = 1;
        f->b2 = 1;
        break;
    case 1:
        f->b0 = 0;
        f->b1 = 0;
        f->b2 = 0;
        break;
    case 2:
        f->b0 = 1;
        f->b1 = 0;
        f->b2 = 0;
        break;
    case 3:
        break;
    }
}
