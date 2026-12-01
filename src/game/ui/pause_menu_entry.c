#include "game/data.h"
#include "game/ui.h"
#include "game/core.h"
#include "game/sound.h"

extern f32 D_004A32CC[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
/* .rodata */

f32 D_004A32B0[0xc];
s32 pause_menu_entry_sbss_00202208;
s32 pause_menu_entry_sbss_00202204;

void PauseMenu_Open(MenuEvent *arg0) {
    UiAnimDraw q;
    UiAnimList a;

    switch (arg0->event) {
    case 0x19:
        pause_menu_entry_bss_004A32C8[0] = 0;
        pause_menu_entry_sbss_00202208 = 0;
        q = pause_menu_open_data_001F31C0;
        a.keys = pause_menu_open_data_001F3160;
        a.count = 5;
        a.lookup = PauseMenu_GetEntry;
        a.pos = -3.0f;
        a.elem_of = 0;
        a.step = 0;
        a.place = 0;
        UiAnim_Set(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(0, 1, pause_menu_entry_bss_004A32C8[0]);
        break;
    case 0x16:
        if (!(D_004A32CC[0] <= 0.0f)) {
            D_004A32CC[0] -= 1.0f;
        } else {
            PauseMenu_Update(arg0);
        }
        break;
    }
}

void PauseMenu_Update(MenuEvent *ev) {
    UiAnim *info;
    s32 i;
    s32 n;
    s32 sel = pause_menu_entry_bss_004A32C8[0];

    if (ev->buttons & 0x2000) {
        Snd_PlaySe(0x69, ev->se_volume);
        switch (pause_menu_entry_bss_004A32C8[0]) {
        case 0:
            ev->unk_8 = 0x15;
            break;
        case 1:
            ev->unk_8 = 0x16;
            break;
        case 2:
            ev->unk_8 = 0x18;
            break;
        case 3:
            ev->unk_8 = 9;
            MenuStack_Push(0x14);
            Loading_SetVisible(0);
            break;
        case 4:
            ev->unk_8 = 0xD;
            MenuStack_Push(0x14);
            Loading_SetVisible(0);
            break;
        }
        D_004A32CC[0] = 0.0f;
        if (pause_menu_entry_sbss_00202208 == 0) {
            UiAnim_Get(0, &info);
            n = info->draw.key_count;
            for (i = 0; i < n; i++) {
                D_004A32B0[i] = info->list.pos - (f32)i;
            }
        }
        pause_menu_entry_sbss_00202208 = 1;
        ev->buttons = 0;
        ev->event = 0x1A;
        UiAnim_SetVisible(0, 0, 0);
        pause_menu_entry_sbss_00202204 = 0;
        return;
    }
    if (ev->buttons & 0x4000) {
        ev->unk_8 = 0x12;
        ev->buttons = 0;
        ev->event = 0x1A;
        UiAnim_SetVisible(0, 0, 0);
        pause_menu_entry_sbss_00202204 = 0;
        pause_menu_entry_sbss_00202208 = 3;
        Snd_PlaySe(0x65, ev->se_volume);
        SndEmit_SetEnabled(1);
        SndCh_ResumePaused();
        return;
    }
    if (ev->buttons & 0x10) {
        sel = pause_menu_entry_bss_004A32C8[0] - 1;
    } else if (ev->buttons & 0x40) {
        sel = pause_menu_entry_bss_004A32C8[0] + 1;
    }
    if (UiAnim_SetTarget(0, 0, pause_menu_entry_bss_004A32C8[0]) != 0) {
        if (pause_menu_entry_bss_004A32C8[0] != sel) {
            Snd_PlaySe(0x66, ev->se_volume);
        }
        pause_menu_entry_sbss_00202208 = 0;
        pause_menu_entry_bss_004A32C8[0] = (sel + 5) % 5;
    }
}

s32 D_001F3140[0x8] = { (s32) "ITEM", (s32) "EQUIPMENT", (s32) "DATABOOK", (s32) "LOAD GAME",
    (s32) "OPTION" };

s32 PauseMenu_GetEntry(s32 i) {
    if (i < 0 || i > 5) {
        return 0;
    }
    return D_001F3140[i];
}

void Pause_DrawText(MenuEvent *ev) {
    UiColor c;

    *(u32 *)&c = 0x80808080;
    Text_Draw(320.0f, 200.0f, "\202o\202`\202t\202r\202d", 1, c, 1.0f); /* ＰＡＵＳＥ */
}

void Pause_HandleEvent(MenuEvent *o) {
    if (o->event == 25) {
        PlayTime_Pause();
    }
    if (o->event == 22 && ((o->buttons & 1) || (o->buttons & 0x4000))) {
        Snd_PlaySe(0x65, o->se_volume);
        o->unk_8 = 18;
        o->buttons = 0;
        o->event = 31;
        PlayTime_Resume();
    }
}

s32 pause_menu_open_data_001F3160[0x8] = { 0, 1, 2, 3, 4, 0, 0, 0 };

UiAnimKey pause_menu_open_data_001F3180[8] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 },
    { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw pause_menu_open_data_001F31C0 = { 0, 5, 0, pause_menu_open_data_001F3180, 7, -3.0f, 0,
    0 };
