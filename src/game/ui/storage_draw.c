#include "m2c.h"
#include "game/data.h"
#include "game/player.h"
#include "game/ui.h"
#include "game/math.h"
#include "common.h"
#include "game/sound.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_004A4350[0x4];

extern UiAnimDraw storage_draw_data_001F32F0;

static void Storage_DrawStatus(MenuEvent *ev, f32 f);
static void Storage_Update(MenuEvent *arg0);
static void StorageProc_Pos(s32 arg0, UiAnimDraw *arg1, UiAnimList *arg2);
void *Msg_GetText(int);
void Menu_DrawStatRing(f32, s8 *, s8 *, s8 *, s8 *);
void Menu_DrawRingD(f32, s8 *);
void Menu_DrawRingE(f32, s8 *);
void Menu_DrawFrame(f32, s32, s32, s32);

void Storage_Draw(MenuEvent *ev) {
    UiColor c;

    Menu_SetFlags(0xC);
    if (!(storage_draw_sdata_00201D90 <= -2.49f)) {
        Storage_DrawStatus(ev, storage_draw_sdata_00201D90);
    }
    if (ev->unk_8 == 0x1F) {
        storage_draw_sdata_00201D90 = Approachf(storage_draw_sdata_00201D90, -0.02f, 3.5f);
        c.w = 0x80FFFFFF;
        if (D_004A4350[0] >= 0) {
            Text_Draw(622.0f, 17.0f, Msg_GetText(D_004A4350[0] + 0x8C), 2, c, 1.0f);
        }
    } else {
        storage_draw_sdata_00201D90 = Approachf(storage_draw_sdata_00201D90, -2.99f, 3.5f);
    }
}

static void Storage_DrawStatus(MenuEvent *ev, f32 f) {
    u16 *p;
    u16 *q;
    ActorCtl *a;
    PlayerData *b;

    PlayerData_Get();
    a = Player_GetBodyState();
    b = PlayerData_Get();
    if (Player_Exists()) {
        p = a->stats;
        q = a->attack;
    } else {
        return;
    }
    Menu_DrawStatRing(f, p, q, 0, 0);
    Menu_DrawRingD(f, b);
    Menu_SetOffset(0, 0);
    Menu_DrawRingE(f, a);
    UiAnim_UpdateAll();
    Menu_DrawFrame(f, 1, 4, D_004A4350[0]);
}

void Storage_Open(MenuEvent *p) {
    UiAnimDraw q;
    UiAnimList a;

    switch (p->event) {
    case 0x19:
        D_004A4350[0] = 0;
        q = storage_draw_data_001F32F0;
        a.keys = storage_draw_data_001F32A0;
        a.count = 4;
        a.lookup = Storage_GetEntry;
        a.pos = -3.0f;
        a.place = StorageProc_Pos;
        a.elem_of = 0;
        a.step = 0;
        UiAnim_Set(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(0, 1, D_004A4350[0]);
        break;
    case 0x16:
        Storage_Update(p);
        break;
    }
}

static void Storage_Update(MenuEvent *arg0) {
    s32 temp_v1;
    s32 var_s0;

    temp_v1 = arg0->buttons;
    var_s0 = D_004A4350[0];
    if (temp_v1 & 0x10) {
        var_s0 -= 1;
        if (var_s0 < 0) {
            var_s0 = 3;
        }
    } else if (temp_v1 & 0x40) {
        var_s0 += 1;
        if (var_s0 > 3) {
            var_s0 = 0;
        }
    } else if (temp_v1 & 0x2000) {
        shop_draw_bss_004A3320[0] = var_s0 + 1;
        arg0->unk_9 = shop_draw_bss_004A3320[0];
        arg0->unk_8 = 0x22;
        MenuStack_Push(0x1F);
        UiAnim_SetVisible(0, 0, 0);
        arg0->buttons = 0;
        arg0->event = 0x1A;
        Snd_PlaySe(0x69, arg0->se_volume);
    } else if (temp_v1 & 0x4000) {
        D_004A4350[0] = 0;
        UiAnim_SetVisible(0, 0, 0);
        arg0->unk_8 = 0x12;
        arg0->buttons = 0;
        arg0->event = 0x1A;
        Shop_ResetPrices();
        Shop_RecalcPrices();
        Snd_PlaySe(0x65, arg0->se_volume);
    }
    if (UiAnim_SetTarget(0, 0, D_004A4350[0]) != 0) {
        if (D_004A4350[0] != var_s0) {
            Snd_PlaySe(0x66, arg0->se_volume);
        }
        D_004A4350[0] = var_s0;
    }
    arg0->buttons = 0;
}

static void StorageProc_Pos(s32 arg0, UiAnimDraw *arg1, UiAnimList *arg2) {
    UiAnim *sp4C;

    UiAnim_Get(0, &sp4C);
    arg1->t = (f32)(arg2->pos - (f32)arg0);
}

const u8 D_001FD830[0x10] = "BUY ITEM\000\000\000\000\000\000\000\000";
const u8 D_001FD840[0x10] = "SELL ITEM\000\000\000\000\000\000\000";
const u8 D_001FD850[0x10] = "PUT ITEM\000\000\000\000\000\000\000\000";
const u8 D_001FD860[0xa] = "DRAW ITEM\000";
s32 D_001F3280[0x8] = { (s32)D_001FD830, (s32)D_001FD840, (s32)D_001FD850, (s32)D_001FD860 };

s32 Storage_GetEntry(s32 i) {
    if (i < 0 || i > 4) {
        return 0;
    }
    return D_001F3280[i];
}

s32 storage_draw_data_001F32A0[0x4] = { 0, 1, 2, 3 };

UiAnimKey storage_draw_data_001F32B0[8] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 },
    { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

f32 storage_draw_sdata_00201D90 = -2.99f;
UiAnimDraw storage_draw_data_001F32F0 = { 0, 5, 0, storage_draw_data_001F32B0, 7, -3.0f, 0, 0 };
