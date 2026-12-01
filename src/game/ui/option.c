#include "m2c.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"

typedef struct {
    u8 b0 : 1;
    u8 r : 7;
} G;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 r : 2;
} F_Option_MainMenu;

extern s32 option_bss_004A10D4[];
extern s32 option_bss_004A10E4[];
extern s32 option_bss_004A10E8[];
extern Qword option_data_001F2D80[0x1];
extern Qword option_data_001F2D90[0x1];
extern u8 D_0020212F;
extern f32 option_bss_004A10D8[];
extern Rec1b option_bss_004A10DC[];
extern s32 option_bss_004A10C4[];
extern s32 option_bss_004A10C8[];
extern GameOptions option_bss_004A1070;
extern UiAnimDraw option_data_001F2D10;
extern s32 option_data_001F2D00[0x4];
extern MenuDialog option_bss_004A1080;
extern UiAnimDraw option_data_001F2CE0;
extern s32 option_data_001F2CD0[0x4];
extern UiAnimDraw option_data_001F2D60;
extern UiAnimDraw option_data_001F2D40;
extern s32 option_data_001F2D30[0x4];
extern const char *option_data_001F2B70[0x4];
extern const char *option_data_001F2B60[0x4];
extern Mtx2 option_data_001F2CB0;
extern const char *option_data_001F2BB0[0x18];
extern const char *option_data_001F2B90[0x8];
extern Mtx2 option_data_001F2C90;
extern const char *option_data_001F2B80[0x4];
extern Mtx2 option_data_001F2C70;
extern const char *option_data_001F2B50[0x4];
extern Mtx2 option_data_001F2C50;
extern Mtx2 option_data_001F2C30;
extern Mtx2 option_data_001F2C10;

static void Option_QuitGame(MenuEvent *o);
static void Option_ScreenSetting(MenuEvent *o);
static void Option_ControllerSetting(MenuEvent *o);
static void Option_SoundSetting(MenuEvent *o);
static void Option_MainMenu(MenuEvent *a0);
static void Option_Open(MenuEvent *p);
static void Option_ResetLayoutA(void);
static void Option_ResetLayoutB(void);
static s32 Option_MapKeyTypeA(s32 x);
static s32 Option_MapKeyTypeB(s32 x);
static const char *Option_MapKeyTypeC(s32 x);
static const char *Option_MapKeyTypeD(s32 x);
static const char *Option_MapKeyTypeE(s32 x);
static const char *Option_MapKeyTypeF(s32 x);
static void OptionProc_DrawKeyAssign(UiSpriteDraw *o, s32 unused, u32 id, s8 *p);
static void Option_DrawSliderValue(UiSpriteDraw *o, u32 kind, s32 alpha);
void *Msg_GetText(int);
void Menu_DrawFrame(s32, s32, s32, f32);
s32 MenuStack_Pop(void);

/* .data */
extern u8 option_rodata_001FCEF0[];

UiAnimKey option_data_001F2A90[6] = { { -2.0f, 4000 }, { -1.0f, 4001 }, { 0.0f, 4002 },
    { 1.0f, 4003 }, { 2.0f, 4004 }, { 0.0f, 0 } };

UiAnimKey option_data_001F2AC0[8] = { { -4.0f, 4000 }, { -3.0f, 4001 }, { -2.0f, 4002 },
    { -1.0f, 4003 }, { 0.0f, 4004 }, { 1.0f, 4005 }, { 1.5f, 4006 }, { 2.0f, 4007 } };

f32 option_data_001F2B00[0x8] = { 0.0f, 5.745e-42f, 0.33f, 5.747e-42f, 0.67f, 5.748e-42f, 1.0f,
    5.75e-42f };

f32 option_data_001F2B20[0x8] = { 1.0f, 5.745e-42f, 1.33f, 5.747e-42f, 1.67f, 5.748e-42f, 2.0f,
    5.75e-42f };

s32 option_bss_004A10E0[0x4];
s32 option_bss_004A10D0[0x4];
s32 option_bss_004A10C0[0x4];
f32 option_lerp_bss_004A10B0[0x4];
/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
MenuDialog option_bss_004A1080;
GameOptions option_bss_004A1070;
f32 option_bss_004A1060[0x4];
u8 option_bss_004A1050[0x10];
s32 option_sbss_00202130;
UiColor option_sbss_0020212C;
s32 option_sbss_00202128;

void Hud_Draw(MenuEvent *ev) {
    if (option_bss_004A10D4[0]) {
        option_sdata_00201D1C += 0.25f * (-1.0f - option_sdata_00201D1C);
    } else {
        option_sdata_00201D1C += 0.25f * -option_sdata_00201D1C;
    }
    if (!(option_sdata_00201D1C <= 0.0f)) {
        option_sdata_00201D1C = 0.0f;
    }
    Menu_SetFlags(4);
    if (option_bss_004A10D4[0] == 1 || option_bss_004A10D4[0] == 2 || option_bss_004A10D4[0] == 3) {
        Menu_SetFlags(8);
    }
    UiAnim_UpdateAll();
    switch (option_bss_004A10D4[0]) {
    case 0:
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E0[0]);
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E4[0]);
        Ui_DrawItemIcon(0, 1, 2, option_bss_004A10E8[0]);
        if (option_bss_004A10D4[0] != 5) {
            UiColor col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_bss_004A10D0[0] + 0x28), 2, col, 1.0f);
        }
        break;
    case 1: {
        u32 i;
        UiList *l;
        UiSpriteGroup *q;

        Ui_DrawItemIcon(1, 1, 3, option_bss_004A10E0[0]);
        l = MenuLayout_Get(5)->lists[1];
        q = MenuLayout_GetGroups(5);
        for (i = 0; i < l->count; i++) {
            if (l->elems) {
                UiElem *e = &l->elems[i];

                if (e->id == 0x1005) {
                    Ui_DrawElem(e, &q[e->group]);
                }
            }
        }
        if (option_bss_004A10D4[0] != 5) {
            UiColor col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_bss_004A10E0[0] + 0x32), 2, col, 1.0f);
        }
        break;
    }
    case 2: {
        u32 i;
        UiList *l;
        UiSpriteGroup *q;

        Ui_DrawItemIcon(1, 1, 3, option_bss_004A10E4[0]);
        l = MenuLayout_Get(5)->lists[3];
        q = MenuLayout_GetGroups(5);
        for (i = 0; i < l->count; i++) {
            if (l->elems) {
                UiElem *e = &l->elems[i];

                if (e->id == 0x1068) {
                    Ui_DrawElem(e, &q[e->group]);
                }
            }
        }
        if (option_bss_004A10D4[0] != 5) {
            UiColor col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_bss_004A10E4[0] + 0x3C), 2, col, 1.0f);
        }
        break;
    }
    case 3: {
        u32 i;
        UiList *l;
        UiSpriteGroup *q;

        Ui_DrawItemIcon(1, 1, 2, option_bss_004A10E8[0]);
        l = MenuLayout_Get(5)->lists[2];
        q = MenuLayout_GetGroups(5);
        for (i = 0; i < l->count; i++) {
            if (l->elems) {
                UiElem *e = &l->elems[i];

                if (e->id == 0x1068) {
                    Ui_DrawElem(e, &q[e->group]);
                }
            }
        }
        if (option_bss_004A10D4[0] != 5) {
            UiColor col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_bss_004A10E8[0] + 0x46), 2, col, 1.0f);
        }
        break;
    }
    case 5:
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E0[0]);
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E4[0]);
        Ui_DrawItemIcon(0, 1, 2, option_bss_004A10E8[0]);
        break;
    }
    Menu_DrawFrame(1, 4 - option_sbss_00202130, option_bss_004A10D0[0], option_sdata_00201D1C);
    Menu_DrawBackground(0);
}

void Option_DrawFrame(MenuEvent *ev) {
    Qword a;
    Qword b;
    u32 i;
    UiList *l;
    UiSpriteGroup *base;

    a = option_data_001F2D80[0];
    b = option_data_001F2D90[0];
    if (option_sbss_00202130 != 0) {
        l = MenuLayout_Get(3)->lists[1];
        base = MenuLayout_GetGroups(3);
        for (i = 0; i < l->count; i++) {
            Ui_DrawList(&l->elems[i], &base[l->elems[i].group], CreditsProc_DrawText, (s32)(0));
        }
        Menu_DrawBackground(0);
        if (ev->unk_8 == 6) {
            if (D_0020212F < 0xC) {
                D_0020212F = 0;
            } else {
                D_0020212F -= 0xC;
            }
        } else {
            D_0020212F += 0xC;
            if (D_0020212F > 0x60) {
                D_0020212F = 0x60;
            }
        }
        Ui_DrawSpriteRotated(0, a.f, b.f, &option_sbss_0020212C, 0.0f, 0);
        Ui_BeginSprites();
    }
}

const char option_rodata_001FD000[0x10] __attribute__((aligned(8))) =
        "\225\220\212\355\225\317\215X";
const char option_rodata_001FD010[0x10] __attribute__((aligned(8))) = "\203C\203x\203\223\203g";
const char option_rodata_001FD020[0x10] __attribute__((aligned(8))) = "\203\201\203j\203\205\201[";
const char option_rodata_001FD030[0x10] __attribute__((aligned(8))) =
        "\203V\203\207\201[\203g\203J\203b\203g";
const char option_rodata_001FD040[0x8] = "\203|\201[\203Y";
const char option_rodata_001FD048[0x8] = "";
const char option_rodata_001FD050[0x8] = "\215U\214\202";
const char option_rodata_001FD058[0x10] __attribute__((aligned(8))) =
        "\215U\214\202\201E\012\217e\211\360\217\234";
const char option_rodata_001FD068[0x10] __attribute__((aligned(8))) =
        "\215U\214\202\201E\224\255\216\313";
const char option_rodata_001FD078[0x10] __attribute__((aligned(8))) =
        "\220\371\211\361\201E\216\213\223_";
const char option_rodata_001FD088[0x8] = "\215\266\220\371\211\361";
const char option_rodata_001FD090[0x8] __attribute__((aligned(8))) = "\211E\220\371\211\361";
const char option_rodata_001FD098[0x8] = "ON";
const char option_rodata_001FD0A0[0x10] = "OFF";

/* the label each key-assign element (ids 200..212) shows, per control type */
const s8 option_key_map_001FD0B0[6][13] = { { 4, 6, 5, 7, 8, 9, 10, 11, 1, 1, 13, 12, 15 },
    { 20, 6, 21, 7, 8, 9, 10, 11, 0, 0, 13, 12, 15 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 1, 1, 13, 12, 2 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 1, 1, 13, 12, 2 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 0, 0, 13, 12, 19 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 0, 0, 13, 12, 19 } };

void Option_Update(MenuEvent *arg0) {
    Option_Open(arg0);
    if (arg0->event == 0x16) {
        switch (option_bss_004A10D4[0]) {
        case 0:
            if (option_sbss_00202130 != 0) {
                arg0->unk_C = 4;
            } else {
                arg0->unk_C = 0;
            }
            Option_MainMenu(arg0);
            break;
        case 1:
            arg0->unk_C = 1;
            Option_SoundSetting(arg0);
            break;
        case 2:
            arg0->unk_C = 2;
            Option_ControllerSetting(arg0);
            break;
        case 3:
            arg0->unk_C = 3;
            Option_ScreenSetting(arg0);
            break;
        case 4:
            Option_QuitGame(arg0);
            break;
        case 5:
            if (!(option_bss_004A10D8[0] <= 12.0f)) {
                if (option_bss_004A10DC[0].b1) {
                    arg0->unk_14.f.b0 = 1;
                } else {
                    arg0->unk_8 = MenuStack_Pop();
                    arg0->buttons = 0;
                    arg0->event = 0x1A;
                }
                UiAnim_SetVisible(0xD, 0, 0);
            }
            break;
        }
    }
}

static void Option_QuitGame(MenuEvent *o) {
    s32 fl;
    s32 v;

    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] <= 10.0f) {
        return;
    }
    fl = o->buttons;
    if (fl & 0x2000) {
        Snd_StopAll();
        Snd_PlaySe(0x69, o->se_volume);
        o->unk_A = 2;
        o->unk_B = 0;
        option_bss_004A10D4[0] = 5;
        option_bss_004A10D8[0] = 0;
        ((Flags8 *)option_bss_004A10DC)[0].f.b1 = 1;
        if (((Flags8 *)option_bss_004A10DC)[0].f.b4) {
            v = option_bss_004A1070.bgm_volume * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Snd_SetSeVolume(v);
            Snd_SetFlagEC15();
        } else {
            Snd_SetSeVolume(0x7F);
        }
    } else if (fl & 0x4000) {
        Snd_PlaySe(0x68, o->se_volume);
        o->unk_A = 2;
        o->unk_B = 0;
        option_sbss_00202128 = 2;
        option_bss_004A10D4[0] = 0;
    }
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
}

static void Option_ScreenSetting(MenuEvent *o) {
    s32 cur;
    u32 old;
    s32 b;

    cur = option_bss_004A10E8[0];
    old = cur;
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] > 20.0f) {
        UiAnim_SetVisible(0xB, 1, 0);
        UiAnim_SetVisible(0xC, 1, 0);
    } else {
        return;
    }
    if (UiAnim_IsDone(0xB)) {
        b = o->buttons;
        switch (option_bss_004A10E8[0]) {
        case 0:
            if (b & 0x20) {
                option_bss_004A1070.vibration = !option_bss_004A1070.vibration;
                Snd_PlaySe(0x6A, o->se_volume);
            }
            if (o->buttons & 0x80) {
                option_bss_004A1070.vibration = !option_bss_004A1070.vibration;
                Snd_PlaySe(0x6A, o->se_volume);
            }
            break;
        case 1:
            if (b & 0x20) {
                if (option_bss_004A1070.control_type < 5) {
                    option_bss_004A1070.control_type++;
                } else {
                    option_bss_004A1070.control_type = 0;
                }
                Snd_PlaySe(0x6A, o->se_volume);
            }
            if (o->buttons & 0x80) {
                if (option_bss_004A1070.control_type > 0) {
                    option_bss_004A1070.control_type--;
                } else {
                    option_bss_004A1070.control_type = 5;
                }
                Snd_PlaySe(0x6A, o->se_volume);
            }
            break;
        }
    }
    if (o->buttons & 0x4000) {
        if (UiAnim_SetTarget(0xB, 1, -4.0f) && UiAnim_SetTarget(0xC, 1, 0.0f)) {
            Snd_PlaySe(0x68, o->se_volume);
            option_bss_004A10D4[0] = 0;
            option_sbss_00202128 = 2;
            return;
        }
    }
    b = o->buttons;
    if (b & 0x10) {
        option_bss_004A10C0[0] = 0;
        cur--;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->buttons &= ~0x10;
    } else if (b & 0x40) {
        option_bss_004A10C0[0] = 0;
        cur++;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->buttons &= ~0x40;
    }
    if (!UiAnim_SetTarget(0xB, 0, option_bss_004A10E8[0])) {
        option_bss_004A10E8[0] = old;
        return;
    }
    if (option_bss_004A10E8[0] != cur) {
        Snd_PlaySe(0x66, o->se_volume);
    }
    option_bss_004A10E8[0] = (cur + 2) % 2;
    UiAnim_SetTarget(0xC, 0, option_bss_004A10E8[0]);
}

static void Option_ControllerSetting(MenuEvent *o) {
    s32 cur;
    u32 old;
    s32 b;

    cur = option_bss_004A10E4[0];
    old = cur;
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] > 20.0f) {
        UiAnim_SetVisible(0xB, 1, 0);
        UiAnim_SetVisible(0xC, 1, 0);
    } else {
        return;
    }
    if (UiAnim_IsDone(0xB)) {
        switch (option_bss_004A10E4[0]) {
        case 0:
            if (o->buttons & 0x20) {
                option_bss_004A1070.move_effect = !option_bss_004A1070.move_effect;
                Snd_PlaySe(0x6A, o->se_volume);
            }
            if (o->buttons & 0x80) {
                option_bss_004A1070.move_effect = !option_bss_004A1070.move_effect;
                Snd_PlaySe(0x6A, o->se_volume);
            }
            break;
        case 1:
            if (o->buttons & 0x20) {
                if (option_bss_004A1070.screen_ratio < 2) {
                    option_bss_004A1070.screen_ratio++;
                } else {
                    option_bss_004A1070.screen_ratio = 0;
                }
                Snd_PlaySe(0x6A, o->se_volume);
            }
            if (o->buttons & 0x80) {
                if (option_bss_004A1070.screen_ratio > 0) {
                    option_bss_004A1070.screen_ratio--;
                } else {
                    option_bss_004A1070.screen_ratio = 2;
                }
                Snd_PlaySe(0x6A, o->se_volume);
            }
            break;
        case 2:
            if ((o->buttons & 0x20) && option_bss_004A1070.brightness < 0x40) {
                Snd_PlaySe(0x6A, o->se_volume);
                option_bss_004A1070.brightness++;
            }
            if ((o->buttons & 0x80) && option_bss_004A1070.brightness > 0) {
                Snd_PlaySe(0x6A, o->se_volume);
                option_bss_004A1070.brightness--;
            }
            break;
        }
    }
    if (o->buttons & 0x4000) {
        if (UiAnim_SetTarget(0xB, 1, -4.0f) && UiAnim_SetTarget(0xC, 1, 1.0f)) {
            Snd_PlaySe(0x68, o->se_volume);
            option_bss_004A10D4[0] = 0;
            option_sbss_00202128 = 2;
            return;
        }
    }
    b = o->buttons;
    if (b & 0x10) {
        option_bss_004A10C0[0] = 0;
        cur--;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->buttons &= ~0x10;
    } else if (b & 0x40) {
        option_bss_004A10C0[0] = 0;
        cur++;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->buttons &= ~0x40;
    }
    if (!UiAnim_SetTarget(0xB, 0, option_bss_004A10E4[0])) {
        option_bss_004A10E4[0] = old;
        return;
    }
    if (option_bss_004A10E4[0] != cur) {
        Snd_PlaySe(0x66, o->se_volume);
    }
    option_bss_004A10E4[0] = (cur + 3) % 3;
    UiAnim_SetTarget(0xC, 0, option_bss_004A10E4[0]);
}

static void Option_SoundSetting(MenuEvent *o) {
    s32 cur;
    u32 old;
    s32 b;
    s32 v;

    cur = option_bss_004A10E0[0];
    old = cur;
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] <= 20.0f) {
        return;
    }
    if (((Flags8 *)option_bss_004A10DC)[0].f.b5) {
        if (Snd_CountActiveVoices()) {
            UiAnim_SetVisible(0xB, 1, 0);
            UiAnim_SetTarget(0xB, 0, option_bss_004A10E0[0]);
            return;
        }
        ((Flags8 *)option_bss_004A10DC)[0].f.b5 = 0;
    }
    if (UiAnim_IsDone(0xB)) {
        switch (option_bss_004A10E0[0]) {
        case 0:
            if (o->buttons & 0x20) {
                option_bss_004A1070.output_mode++;
                Snd_PlaySe(0x6A, o->se_volume);
            }
            if (o->buttons & 0x80) {
                if (option_bss_004A1070.output_mode > 0) {
                    option_bss_004A1070.output_mode--;
                } else {
                    option_bss_004A1070.output_mode = 2;
                }
                Snd_PlaySe(0x6A, o->se_volume);
            }
            option_bss_004A1070.output_mode = option_bss_004A1070.output_mode % 3u;
            switch (option_bss_004A1070.output_mode) {
            case 0:
                Snd_SetOutputMode(0);
                break;
            case 1:
                Snd_SetOutputMode(1);
                break;
            case 2:
                Snd_SetOutputMode(2);
                break;
            }
            break;
        case 1:
            if ((o->buttons & 0x20) && option_bss_004A1070.se_volume < 0x40) {
                Snd_PlaySe(0x6A, o->se_volume);
                option_bss_004A1070.se_volume++;
            }
            if ((o->buttons & 0x80) && option_bss_004A1070.se_volume > 0) {
                Snd_PlaySe(0x6A, o->se_volume);
                option_bss_004A1070.se_volume--;
            }
            v = option_bss_004A1070.se_volume * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Snd_SetBgmVolume(v);
            break;
        case 2:
            if ((o->buttons & 0x20) && option_bss_004A1070.bgm_volume < 0x40) {
                Snd_PlaySe(0x6A, o->se_volume);
                option_bss_004A1070.bgm_volume++;
            }
            if ((o->buttons & 0x80) && option_bss_004A1070.bgm_volume > 0) {
                Snd_PlaySe(0x6A, o->se_volume);
                option_bss_004A1070.bgm_volume--;
            }
            v = option_bss_004A1070.bgm_volume * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Snd_SetSeVolume(v);
            break;
        }
    }
    if (o->buttons & 0x4000) {
        if (UiAnim_SetTarget(0xB, 1, -4.0f)) {
            Snd_PlaySe(0x68, o->se_volume);
            option_bss_004A10D4[0] = 0;
            option_sbss_00202128 = 2;
            return;
        }
    }
    b = o->buttons;
    if (b & 0x10) {
        option_bss_004A10C0[0] = 0;
        cur--;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->buttons &= ~0x10;
    } else if (b & 0x40) {
        option_bss_004A10C0[0] = 0;
        cur++;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->buttons &= ~0x40;
    }
    if (!UiAnim_SetTarget(0xB, 0, option_bss_004A10E0[0])) {
        option_bss_004A10E0[0] = old;
        return;
    }
    if (cur != option_bss_004A10E0[0]) {
        Snd_PlaySe(0x66, o->se_volume);
    }
    option_bss_004A10E0[0] = (cur + 3) % 3;
}

static inline void fill(void) {
    UiAnim *p;
    s32 i;
    s32 n;

    UiAnim_Get(13, &p);
    n = p->draw.key_count;
    for (i = 0; i < n; i++) {
        option_lerp_bss_004A10B0[i] = p->list.pos - i;
    }
}

static void Option_MainMenu(MenuEvent *a0) {
    s32 cur;
    s32 nxt;
    s32 flags;
    s32 v;
    UiAnimDraw q;
    UiAnimList a;

    option_bss_004A1080.on_ready = 0;
    option_bss_004A1080.msg = 0x2B;
    option_bss_004A1080.prompt = 3;
    option_bss_004A1080.scale = 1.0f;
    option_bss_004A1080.on_draw = 0;
    cur = option_bss_004A10D0[0];
    nxt = cur;
    if (!((F_Option_MainMenu *)option_bss_004A10DC)[0].b3) {
        flags = a0->buttons;
        if (flags & 0x2000) {
            Snd_PlaySe(0x67, a0->se_volume);
            switch (option_bss_004A10D0[0]) {
            case 0:
                option_bss_004A10D4[0] = 1;
                option_bss_004A10E0[0] = 0;
                q = option_data_001F2D10;
                a.keys = option_data_001F2D00;
                a.count = 3;
                a.lookup = Option_MapKeyTypeE;
                a.elem_of = Option_MapKeyTypeB;
                a.step = 0;
                a.place = 0;
                a.pos = option_data_001F2AC0[0].t;
                UiAnim_Set(11, &q, &a);
                UiAnim_SetTarget(11, 0, 0.0f);
                UiAnim_SetVisible(11, 0, 0);
                ((F_Option_MainMenu *)option_bss_004A10DC)[0].b4 = 1;
                ((F_Option_MainMenu *)option_bss_004A10DC)[0].b5 = 1;
                v = option_bss_004A1070.bgm_volume * 2;
                if (v > 0x7F) {
                    v = 0x7F;
                }
                Snd_SetAllPortVolume(0x7F);
                Snd_SetSeVolume(v);
                break;
            case 1:
                option_bss_004A10D4[0] = 2;
                option_bss_004A10E4[0] = 0;
                Option_ResetLayoutB();
                break;
            case 2:
                option_bss_004A10D4[0] = 3;
                option_bss_004A10E8[0] = 0;
                Option_ResetLayoutA();
                break;
            case 3:
                option_bss_004A10D4[0] = 4;
                MenuProc_Run(&option_bss_004A1080);
                a0->unk_A = 1;
                break;
            }
            option_bss_004A10D8[0] = 0.0f;
            if (option_sbss_00202128 == 0) {
                fill();
            }
            option_sbss_00202128 = 1;
            return;
        } else if (flags & 0x4000) {
            Snd_PlaySe(0x69, a0->se_volume);
            option_bss_004A10D8[0] = 0.0f;
            option_bss_004A10D4[0] = 5;
            if (option_sbss_00202128 == 0) {
                fill();
            }
            option_sbss_00202128 = 3;
            UiAnim_SetVisible(13, 0, 1);
            Strm_SetFadeStep(-0x666);
            if (((F_Option_MainMenu *)option_bss_004A10DC)[0].b4) {
                v = option_bss_004A1070.bgm_volume * 2;
                if (v > 0x7F) {
                    v = 0x7F;
                }
                Snd_SetSeVolume(v);
                Snd_SetFlagEC15();
            } else {
                Snd_SetSeVolume(0x7F);
            }
            return;
        } else if (flags & 0x10) {
            if (option_sbss_00202128 == 0) {
                nxt = cur - 1;
                a0->buttons = flags & ~0x10;
            }
        } else if (flags & 0x40) {
            if (option_sbss_00202128 == 0) {
                nxt = cur + 1;
                a0->buttons = flags & ~0x40;
            }
        }
    }
    if (!UiAnim_SetTarget(13, 0, option_bss_004A10D0[0])) {
        option_bss_004A10D0[0] = cur;
        return;
    }
    if (nxt != option_bss_004A10D0[0]) {
        Snd_PlaySe(0x66, a0->se_volume);
    }
    v = 4 - option_sbss_00202130;
    option_bss_004A10D0[0] = (nxt + v) % v;
}

static void Option_Open(MenuEvent *p) {
    UiAnimDraw q;
    UiAnimList a;

    switch (p->event) {
    case 0x19:
        option_bss_004A10D8[0] = 0.0f;
        option_bss_004A10D4[0] = 0;
        option_bss_004A10D0[0] = 1;
        option_bss_004A10C0[0] = 0;
        ((f32 *)option_bss_004A10C8)[0] = 0.0f;
        ((f32 *)option_bss_004A10C4)[0] = 0.0f;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b2 = 0;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b1 = 0;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b4 = 0;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b5 = 1;
        option_sbss_00202128 = 0;
        q = option_data_001F2CE0;
        q.t = option_data_001F2A90[0].t;
        a.keys = option_data_001F2CD0;
        a.count = 4 - option_sbss_00202130;
        a.lookup = Option_MapKeyTypeF;
        a.pos = option_data_001F2A90[0].t;
        a.elem_of = 0;
        a.step = 0;
        a.place = Option_LerpLayout;
        UiAnim_Set(13, &q, &a);
        UiAnim_SetTarget(13, 0, 0.0f);
        UiAnim_SetVisible(13, 0, 1);
        if (option_sbss_00202130) {
            MenuProc_Set(&option_bss_004A1080, 0x2C, 2, OptionProc_Back, 0, 1.0f);
            MenuProc_Run(&option_bss_004A1080);
            ((F_Option_MainMenu *)option_bss_004A10DC)[0].b3 = 1;
            p->unk_A = 1;
        }
        if (option_sbss_00202130) {
            p->unk_C = 4;
        } else {
            p->unk_C = 0;
        }
        break;
    case 0x1B:
        break;
    case 0:
        UiAnim_SetVisible(13, 1, 1);
        break;
    case 0x16:
        break;
    case 0x1A:
        break;
    case 0x1C:
        break;
    case 0x1E:
        Strm_Stop();
        break;
    }
    option_bss_004A10D8[0] += 1.0f;
    option_bss_004A10C0[0] += 5;
    option_bss_004A10C0[0] %= 180;
    ((f32 *)option_bss_004A10C4)[0] = 10.0f * sinf(PI * option_bss_004A10C0[0] / 180.0f);
    ((f32 *)option_bss_004A10C8)[0] = -10.0f * sinf(PI * option_bss_004A10C0[0] / 180.0f);
}

static void Option_ResetLayoutA(void) {
    UiAnimDraw q;
    UiAnimList a;

    q = option_data_001F2D60;
    a.keys = option_sdata_00201D10;
    a.count = 2;
    a.lookup = Option_MapKeyTypeC;
    a.pos = option_data_001F2AC0[0].t;
    a.elem_of = 0;
    a.step = 0;
    a.place = 0;
    UiAnim_Set(11, &q, &a);
    UiAnim_SetTarget(11, 0, 0.0f);
    UiAnim_SetVisible(11, 0, 0);
    q.t = 0;
    q.proc = OptionProc_DrawKeyAssign;
    q.elem = 8;
    q.keys = option_data_001F2B00;
    q.key_count = 4;
    a.keys = &option_sdata_00201D18;
    a.count = 1;
    a.lookup = 0;
    a.pos = option_data_001F2B00[0];
    a.elem_of = 0;
    UiAnim_Set(12, &q, &a);
    UiAnim_SetTarget(12, 0, 1.0f);
    UiAnim_SetVisible(12, 0, 0);
}

static void Option_ResetLayoutB(void) {
    UiAnimDraw q;
    UiAnimList a;

    q = option_data_001F2D40;
    a.keys = option_data_001F2D30;
    a.count = 3;
    a.lookup = Option_MapKeyTypeD;
    a.pos = option_data_001F2AC0[0].t;
    a.elem_of = Option_MapKeyTypeA;
    a.step = 0;
    a.place = 0;
    UiAnim_Set(11, &q, &a);
    UiAnim_SetTarget(11, 0, 0.0f);
    UiAnim_SetVisible(11, 0, 0);
    q.elem = 8;
    q.t = 1.0f;
    q.keys = option_data_001F2B20;
    q.key_count = 4;
    a.keys = &option_sdata_00201D08;
    a.count = 1;
    a.lookup = 0;
    a.pos = option_data_001F2B20[0];
    a.elem_of = 0;
    UiAnim_Set(12, &q, &a);
    UiAnim_SetTarget(12, 0, 1.0f);
    UiAnim_SetVisible(12, 0, 0);
}

static s32 Option_MapKeyTypeA(s32 x) {
    switch (x) {
    case 0:
    case 1:
        return 4;
    case 2:
        return 0;
    }
    return 0;
}

static s32 Option_MapKeyTypeB(s32 x) {
    switch (x) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 8;
    }
    return 0;
}

static const char *Option_MapKeyTypeC(s32 x) {
    switch (x) {
    case 0:
    case 1:
        return option_sdata_00201CF8[x];
    }
    return 0;
}

static const char *Option_MapKeyTypeD(s32 x) {
    switch (x) {
    case 0:
    case 1:
    case 2:
        return option_data_001F2B70[x];
    }
    return 0;
}

static const char *Option_MapKeyTypeE(s32 x) {
    switch (x) {
    case 0:
    case 1:
    case 2:
        return option_data_001F2B60[x];
    }
    return 0;
}

const char *D_001F2B40[0x4] = { str_sound_setting_001FCE08, option_rodata_001FCE18,
    option_rodata_001FCE30, option_rodata_001FCE50 };

static const char *Option_MapKeyTypeF(s32 x) {
    switch (x) {
    case 0:
    case 1:
    case 2:
    case 3:
        return D_001F2B40[x];
    }
    return 0;
}

static void OptionProc_DrawKeyAssign(UiSpriteDraw *o, s32 unused, u32 id, s8 *p) {
    Mtx2 t;
    UiColor col;
    s32 k;
    s32 dx;
    const char **str;
    f32 sc;
    s32 on;

    on = *(s32 *)(p + 8);
    t = option_data_001F2CB0;
    if (on != 0) {
        if (id < 200) {
            t.x = o->x;
            t.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &t, 0);
        } else if (id == 301) {
            if (option_bss_004A1070.control_type == 0 || option_bss_004A1070.control_type == 1) {
                t.x = o->x;
                t.y = o->y;
                Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &t, 0);
            }
        } else if (id == 300) {
            if ((u32)(option_bss_004A1070.control_type - 2) <= 2 ||
                    option_bss_004A1070.control_type == 5) {
                t.x = o->x;
                t.y = o->y;
                Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &t, 0);
            }
        } else {
            k = option_key_map_001FD0B0[option_bss_004A1070.control_type][id - 200];
            dx = -2;
            if (k == 16) {
                sc = 0.95f;
            } else {
                sc = 1.0f;
            }
            col.w = 0x80808080;
            col.b[3] = o->color.b[3] * 2;
            o->top += 1.0f;
            str = &option_data_001F2BB0[k];
            if (strlen(*str) > 8) {
                if (k == 1) {
                    dx = -3;
                }
                if (k == 4 || k == 5) {
                    dx = -7;
                }
                Text_DrawScaledH(o->left, o->top, dx, *str, 1, col, sc);
            } else {
                Text_Draw(o->left, o->top, *str, 1, col, 1.0f);
            }
        }
    }
}

void OptionProc_DrawSound(UiSpriteDraw *o, s32 unused, u32 kind, OptionRow *b) {
    UiColor col;
    Mtx2 s;
    char *h;
    s32 r;
    UiSprite *e;

    h = b->label;
    s = option_data_001F2C90;
    col.c.r = col.c.g = col.c.b = 0x80;
    col.c.a = 0x40;
    if (h != 0) {
        if (kind < 0xC8) {
            s.x = o->x;
            s.y = o->y;
            col = o->color;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &col, &s, 0);
            return;
        }
        r = UiAnim_IsDone(0xB);
        switch (kind) {
        case 0xC8:
            if (b->x4 == 0xFA4) {
                e = MenuLayout_GetGroups(0)[18].sprites;
                s.x = o->left;
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &o->color, &s, 0);
            }
            break;
        case 0xC9:
            col.w = 0x80808080;
            col.c.a = o->color.c.a * 2;
            Text_Draw(o->left, o->top, h, 0, col, 0.83333331f);
            break;
        case 0xCA:
            col.w = 0x80808080;
            col.c.a = o->color.c.a * 2;
            if (b->x0 == 0) {
                Text_Draw(o->left, o->top, option_sdata_00201D00[!option_bss_004A1070.vibration], 1,
                        col, 0.83333331f);
            } else if (b->x0 == 1) {
                Text_Draw(o->left, o->top, option_data_001F2B90[option_bss_004A1070.control_type],
                        1, col, 0.83333331f);
            }
            break;
        case 0xCB:
            if (r != 0 && b->x4 == 0xFA4) {
                e = &MenuLayout_GetGroups(0)[16].sprites[1];
                s.x = o->left + ((f32 *)option_bss_004A10C8)[0];
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, 1);
            }
            break;
        case 0xCC:
            if (r != 0 && b->x4 == 0xFA4) {
                e = MenuLayout_GetGroups(0)[16].sprites;
                s.x = o->left + ((f32 *)option_bss_004A10C4)[0];
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, 1);
            }
            break;
        case 0x190:
            s.x = o->x;
            s.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, 0);
            break;
        }
    }
}

void OptionProc_DrawScreen(UiSpriteDraw *o, s32 unused, u32 kind, OptionRow *b) {
    UiColor col;
    Mtx2 s;
    char *h;
    s32 alpha;
    s32 r;
    UiSprite *e;

    h = b->label;
    s = option_data_001F2C70;
    alpha = 0x40;
    col.c.r = col.c.g = col.c.b = 0x80;
    col.c.a = alpha;
    if (h != 0) {
        if (kind < 0xC8) {
            s.x = o->x;
            s.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, 0);
            return;
        }
        if (b->x0 == 2) {
            alpha = option_bss_004A1070.brightness;
        }
        r = UiAnim_IsDone(0xB);
        switch (kind) {
        case 0xC8:
            if (b->x4 == 0xFA4) {
                e = MenuLayout_GetGroups(0)[18].sprites;
                s.x = o->left;
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &o->color, &s, 0);
            }
            break;
        case 0xC9:
            col.w = 0x80808080;
            col.c.a = o->color.c.a * 2;
            Text_Draw(o->left, o->top, h, 0, col, 0.83333331f);
            break;
        case 0xCA:
            col.w = 0x80808080;
            col.c.a = o->color.c.a * 2;
            if (b->x0 == 0) {
                Text_Draw(o->left, o->top, option_sdata_00201D00[!option_bss_004A1070.move_effect],
                        1, col, 0.83333331f);
            } else if (b->x0 == 1) {
                Text_Draw(o->left, o->top, option_data_001F2B80[option_bss_004A1070.screen_ratio],
                        1, col, 0.83333331f);
            }
            break;
        case 0xCB:
            if (r != 0 && b->x4 == 0xFA4) {
                e = &MenuLayout_GetGroups(0)[16].sprites[1];
                s.x = o->left + ((f32 *)option_bss_004A10C8)[0];
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, 1);
            }
            break;
        case 0xCC:
            if (r != 0 && b->x4 == 0xFA4) {
                e = MenuLayout_GetGroups(0)[16].sprites;
                s.x = o->left + ((f32 *)option_bss_004A10C4)[0];
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, 1);
            }
            break;
        }
        Option_DrawSliderValue(o, kind, alpha);
    }
}

void OptionProc_DrawController(UiSpriteDraw *o, s32 unused, u32 kind, OptionRow *b) {
    UiColor col;
    Mtx2 s;
    char *h;
    s32 alpha;
    s32 r;
    UiSprite *e;

    h = b->label;
    s = option_data_001F2C50;
    alpha = 0x40;
    col.c.r = col.c.g = col.c.b = 0x80;
    col.c.a = alpha;
    if (h != 0) {
        if (kind < 0xC8) {
            s.x = o->x;
            s.y = o->y;
            Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, 0);
            return;
        }
        if (b->x0 == 1) {
            alpha = option_bss_004A1070.se_volume;
        }
        if (b->x0 == 2) {
            alpha = option_bss_004A1070.bgm_volume;
        }
        r = UiAnim_IsDone(0xB);
        switch (kind) {
        case 0xC8:
            if (b->x4 == 0xFA4) {
                e = MenuLayout_GetGroups(0)[18].sprites;
                s.x = o->left;
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &o->color, &s, 0);
            }
            break;
        case 0xC9:
            col.w = 0x80808080;
            col.c.a = o->color.c.a * 2;
            Text_Draw(o->left, o->top, h, 0, col, 0.83333331f);
            break;
        case 0xCA:
            col.w = 0x80808080;
            col.c.a = o->color.c.a * 2;
            Text_Draw(o->left, o->top, option_data_001F2B50[option_bss_004A1070.output_mode], 1,
                    col, 0.83333331f);
            break;
        case 0xCB:
            if (r != 0 && b->x4 == 0xFA4) {
                e = &MenuLayout_GetGroups(0)[16].sprites[1];
                s.x = o->left + ((f32 *)option_bss_004A10C8)[0];
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, 1);
            }
            break;
        case 0xCC:
            if (r != 0 && b->x4 == 0xFA4) {
                e = MenuLayout_GetGroups(0)[16].sprites;
                s.x = o->left + ((f32 *)option_bss_004A10C4)[0];
                s.y = o->top;
                Ui_DrawSprite(e->tex, e->rect, e->uv.v, &col, &s, 1);
            }
            break;
        }
        Option_DrawSliderValue(o, kind, alpha);
    }
}

void OptionProc_DrawMain(UiSpriteDraw *o, s32 unused, u32 kind, OptionRow *b) {
    Mtx2 s;
    UiColor col;
    char *h;

    h = b->label;
    s = option_data_001F2C30;
    if (h == 0) {
        return;
    }
    if (kind < 200) {
        s.x = o->x;
        s.y = o->y;
        col = o->color;
        if (option_bss_004A10D4[0] != 0 && b->x4 == 0xFA2) {
            col.c.r = col.c.g = col.c.b = 0x40;
        }
        Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &col, &s, kind);
        return;
    }
    switch (kind) {
    case 200:
        col.w = 0x80808080;
        col.c.a = o->color.c.a * 2;
        o->top += 4.0f;
        if (strlen((void *)h) < 16) {
            o->top += 9.0f;
        }
        Text_Draw(o->left, o->top, h, 0, col, 0.83333331f);
        break;
    }
}

static void Option_DrawSliderValue(UiSpriteDraw *o, u32 kind, s32 alpha) {
    UiColor col;
    Mtx2 s;
    Float4 v10;
    Vec v0;
    s8 buf[0x400];
    f32 f;

    s = option_data_001F2C10;
    switch (kind) {
    case 0xCD:
        col.c.b = 0x40;
        col.c.r = 0x40;
        col.c.a = 0x40;
        f = 0.015625f * alpha;
        col.c.g = 0x60;
        Menu_DrawBackground(0);
        Ui_BeginSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        s.x = o->x;
        s.y = o->y;
        v10 = o->uv;
        v0 = o->rect.v;
        o->uv.v[2] = o->uv.v[2] * f;
        o->rect.f[2] = v0.x + f * (v0.z - v0.x);
        Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &col, &s, 0);
        o->uv = v10;
        o->rect.v = v0;
        Menu_DrawBackground(0);
        Ui_BeginSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        break;
    case 0xCE:
        s.x = o->x;
        s.y = o->y;
        Ui_DrawSprite(o->tex, o->rect.f, o->uv.v, &o->color, &s, 0);
        break;
    case 0xCF:
        col.c.r = 0x80 - alpha;
        col.c.g = alpha + 0x80;
        col.c.b = alpha + 0x80;
        col.c.a = o->color.c.a * 2;
        if (alpha < 0x40) {
            sprintf(buf, "%d");
        } else {
            sprintf(buf, "MAX");
        }
        Text_DrawScaledH(o->left, o->top, -1, buf, 0, col, 0.83333331f);
        Menu_DrawBackground(0);
        break;
    }
}

/* .data */
const char *option_data_001F2B50[0x4] = { str_mono_001FCE60, str_stereo_001FCE68,
    option_rodata_001FCE70, 0 };

const char *option_data_001F2B60[0x4] = { str_sound_001FCE88, option_rodata_001FCE90,
    option_rodata_001FCEA0, 0 };

const char *option_data_001F2B70[0x4] = { option_rodata_001FCEB0, str_screen_ratio_001FCEC0,
    option_rodata_001FCED0, 0 };

const char *option_data_001F2B80[0x4] = { option_rodata_001FCEE0, str169_001FCEE8,
    (char *)option_rodata_001FCEF0, 0 };

const char *option_data_001F2B90[0x8] = { option_rodata_001FCF20, option_rodata_001FCF30,
    option_rodata_001FCF40, option_rodata_001FCF50, option_rodata_001FCF68, option_rodata_001FCF80,
    0, 0 };

const char *option_data_001F2BB0[0x18] = { option_rodata_001FCF98, option_rodata_001FCFA0,
    option_rodata_001FCFB0, option_rodata_001FCFC0, option_rodata_001FCFC8, option_rodata_001FCFD8,
    option_rodata_001FCFE8, option_rodata_001FCFF0, option_rodata_001FCFF8, option_rodata_001FD000,
    option_rodata_001FD010, option_rodata_001FD020, option_rodata_001FD030, option_rodata_001FD040,
    option_rodata_001FD048, option_rodata_001FD050, option_rodata_001FD058, option_rodata_001FD068,
    option_rodata_001FD050, option_rodata_001FD078, option_rodata_001FD088, option_rodata_001FD090,
    0, 0 };

Mtx2 option_data_001F2C10 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_data_001F2C30 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_data_001F2C50 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_data_001F2C70 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_data_001F2C90 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_data_001F2CB0 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
s32 option_data_001F2CD0[0x4] = { 0, 1, 2, 3 };

UiAnimDraw option_data_001F2CE0 = { 5, 0, 0, option_data_001F2A90, 5, 0.0f, 0,
    OptionProc_DrawMain };

s32 option_data_001F2D00[0x4] = { 0, 1, 2, 0 };

UiAnimDraw option_data_001F2D10 = { 5, 1, 0, option_data_001F2AC0, 8, 0.0f, 0,
    OptionProc_DrawController };

s32 option_data_001F2D30[0x4] = { 0, 1, 2, 0 };

UiAnimDraw option_data_001F2D40 = { 5, 3, 0, option_data_001F2AC0, 8, 0.0f, 0,
    OptionProc_DrawScreen };

UiAnimDraw option_data_001F2D60 = { 5, 2, 0, option_data_001F2AC0, 8, 0.0f, 0,
    OptionProc_DrawSound };

Qword option_data_001F2D80[0x1] = { { .f = { 0.0f, 0.0f, 640.0f, 480.0f } } };
Qword option_data_001F2D90[0x1] = { { .f = { 0.0f, 0.0f, 128.0f, 128.0f } } };

const char *option_sdata_00201CF8[0x2] = { ((char *)option_rodata_001FCEF0 + 0x10),
    ((char *)option_rodata_001FCEF0 + 0x20) };

const char *option_sdata_00201D00[0x2] = { option_rodata_001FD098, option_rodata_001FD0A0 };
s32 option_sdata_00201D08 = 2;
s32 option_sdata_00201D10[0x2] = { 0, 1 };
s32 option_sdata_00201D18 = 1;
f32 option_sdata_00201D1C = -1.0f;
