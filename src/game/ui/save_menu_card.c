#include "common.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/sound.h"
#include "sdk/string.h"

static inline s32 start_SaveMenu_Load(MenuEvent *o, s32 r) {
    if (r == 1) {
        MenuDialog_Init(&save_menu_bss_004A1020, 0x79, 2, SaveMenu_Retry, 0, 1.0f);
        MenuDialog_Open(&save_menu_bss_004A1020);
        o->dialog = 1;
        o->modal = 1;
        option_bss_004A1050.unk_4 = 0;
        option_bss_004A1050.step = 0;
        return 1;
    }
    return 0;
}

void SaveMenu_Load(MenuEvent *ev) {
    s32 s = 0;
    CardFiles buf = { 0 };
    s32 n;
    s32 r;

    n = SaveSys_GetPort();
    r = SaveSys_GetCurCardKind();
    SaveMenu_UpdateCardFlags(0, &option_bss_004A1050.card[0].flags);
    SaveMenu_UpdateCardFlags(1, &option_bss_004A1050.card[1].flags);
    if (start_SaveMenu_Load(ev, r)) {
        return;
    }
    switch (option_bss_004A1050.step) {
    case 0:
        if (SaveSys_StartScan(0, 0) == 0) {
            Save_BuildOptions(&card_options[n]);
            memset(Save_GetSlotInfo(0), 0, 8);
            option_bss_004A1050.step++;
        }
        break;
    case 1:
        SaveSys_GetRequest(&s);
        if (s == 0) {
            option_bss_004A1050.step++;
        }
        start_SaveMenu_Load(ev, s);
        break;
    case 2:
        SaveSys_GetFileStates(&buf);
        if ((buf.slots[0] == 1) | (buf.slots[1] == 1) | (buf.slots[2] == 1) | (buf.slots[3] == 1) |
                (buf.slots[4] == 1) | (buf.slots[5] == 1) | (buf.slots[6] == 1)) {
            if (buf.sys[3] == 1) {
                if (SaveSys_StartReadFile(-1, &card_options[n], sizeof(SaveOptions)) != -1) {
                    option_bss_004A1050.step++;
                }
            } else {
                option_bss_004A1050.unk_4 = 0;
                option_bss_004A1050.step = 0;
                option_bss_004A1050.alpha = 128.0f;
                MenuStack_Push(9);
                ev->menu = 0xB;
                ev->buttons = 0;
                ev->event = 0x1A;
                ev->dialog = 2;
            }
        } else {
            MenuDialog_Init(&save_menu_bss_004A1020, 0x78, 2, SaveMenu_CheckCard, 0, 1.0f);
            MenuDialog_Open(&save_menu_bss_004A1020);
            option_bss_004A1050.unk_4 = 0;
            option_bss_004A1050.step = 0;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&s);
        } while (s == 2);
        if (s == 0) {
            option_bss_004A1050.step++;
        }
        start_SaveMenu_Load(ev, s);
        break;
    case 4:
        SaveSys_GetFileStates(&buf);
        if (buf.slots[7] == 1) {
            if (SaveSys_StartReadFile(7, Save_GetSlotInfo(0), 0xF0) != -1) {
                option_bss_004A1050.step++;
            } else {
                option_bss_004A1050.step = 0;
            }
        } else {
            option_bss_004A1050.step++;
            option_bss_004A1050.step++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&s);
        } while (s == 2);
        if (s == 0) {
            option_bss_004A1050.step++;
        }
        start_SaveMenu_Load(ev, s);
        break;
    case 6:
        option_bss_004A1050.step++;
        option_bss_004A1050.alpha = 128.0f;
        option_bss_004A1050.unk_4 = 0;
        MenuStack_Push(9);
        ev->menu = 0xB;
        ev->buttons = 0;
        ev->event = 0x1A;
        ev->dialog = 2;
        break;
    case 7:
        if (ev->event == 0x1E) {
            option_bss_004A1050.step = 0;
        }
        break;
    }
}

static inline s32 start_SaveMenu_CheckCard(MenuEvent *o, s32 r) {
    if (r == 1) {
        MenuDialog_Init(&save_menu_bss_004A1020, 0x79, 2, SaveMenu_Retry, 0, 1.0f);
        MenuDialog_Open(&save_menu_bss_004A1020);
        o->dialog = 1;
        o->modal = 1;
        option_bss_004A1050.unk_4 = 0;
        option_bss_004A1050.step = 0;
        return 1;
    }
    return 0;
}

void SaveMenu_CheckCard(MenuEvent *ev) {
    s32 r;

    SaveMenu_UpdateCardFlags(0, &option_bss_004A1050.card[0].flags);
    SaveMenu_UpdateCardFlags(1, &option_bss_004A1050.card[1].flags);
    r = SaveSys_GetCurCardKind();
    SaveMenu_UpdateCardFlags(0, &option_bss_004A1050.card[0].flags);
    SaveMenu_UpdateCardFlags(1, &option_bss_004A1050.card[1].flags);
    if (!start_SaveMenu_CheckCard(ev, r) && (ev->buttons & 0x2000)) {
        ev->dialog = 2;
    }
}

void SaveMenu_Retry(MenuEvent *ev) {
    SaveMenu_UpdateCardFlags(0, &option_bss_004A1050.card[0].flags);
    SaveMenu_UpdateCardFlags(1, &option_bss_004A1050.card[1].flags);
    if (ev->buttons & 0x2000) {
        ev->dialog = 2;
        Snd_PlaySe(0x67, ev->se_volume);
    }
}

void SaveMenu_UpdateCardFlags(s32 a0, Flags8 *f) {
    switch (SaveSys_GetCardKind(a0)) {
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
