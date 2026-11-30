#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/gfx.h"
typedef union { u128 q; u32 w[4]; } V;
typedef union { u32 w; u8 b[4]; } C;
typedef struct { u8 p:2; u8 v:1; } B;
typedef struct { u8 pad[0xA]; u16 xA; u8 padC[0x31]; u8 x3D; u8 pad3E[0x52]; } E_Notify_DrawItemGet_0_0019F050;
typedef struct { u8 b[256]; } Buf;
typedef union { s32 w; u8 b[4]; } Col;
typedef struct { u8 pad[2]; u8 x2; } Ent;
typedef struct { u8 pad[4]; u8 x4; } Ent4;
typedef struct { u8 pad[6]; u8 x6; u8 pad7[0x89]; } E_Notify_DrawItemGold_0_0019FA00;
typedef struct { u8 x0; u8 x1; u8 x2; u8 x3; u8 x4; u8 x5; } Q;
extern s32 gShopBss_004A3328[];
extern B gShopBss_004A332C[];
extern u16 gShopBss_004A3310[];
extern V gPauseMenuOpenData_001F3200[];
extern V gPauseMenuOpenData_001F3210[];
extern s8 gNotifyRodata_001FD698[];
extern s8 gNotifyRodata_001FD6A0[];
extern s8 gNotifyRodata_001FD6A8[];
extern s32 gNotifyBss_004A3324[];
void Notify_DrawBackground_0_0019EF60(s8 *arg0);
void GsPkt_SetReg_3_001543E0(s32, s32);
void Ui_DrawSpriteRotated_1_00182080(s32, f32, V *, V *, C *, s32);
void Text_Draw_2_001875C0(s8 *, s32, s32, f32, f32, f32);
static inline void Notify_DrawText(f32 x, f32 y, f32 z, void *s, s32 k, Col * c) { Text_Draw_2_001875C0(s, k, c->w, x, y, z); }
void *Msg_GetText_2_00195B10(s32);
void *DbItem_Find_1_0019D510(u16);
void sprintf(s8 *, s8 *, ...);
void strcpy(void *, void *);
E_Notify_DrawItemGet_0_0019F050* Item_GetTable_1_001AFC90(void);
void *Inventory_GetEntry_1_001CC3F0(s16);
void *Inventory_GetSlot_1_001A97D0(s32);

/* Notify_DrawBackground_0_0019EF60 */
void Notify_DrawBackground_0_0019EF60(s8 *arg0) {
    C col;
    V a;
    V b;

    a = gPauseMenuOpenData_001F3200[0];
    b = gPauseMenuOpenData_001F3210[0];
    col.w = 0x80808080;
    col.b[3] = gNotifyBss_004A3324[0];
    if (gShopBss_004A332C[0].v) {
        gNotifyBss_004A3324[0] = 0;
        gShopBss_004A3328[0] = 0x41200000;
        gShopBss_004A331C[0] = 0;
        arg0[0xA] = 2;
    }
    GsPkt_BeginAD_3_001545D0();
    GsPkt_SetReg_3_001543E0(0x42, 0x46);
    GsPkt_Flush_1_001544C0();
    Ui_DrawSpriteRotated_1_00182080(0, 0.0f, &a, &b, &col, 0);
    Ui_BeginSprites_1_00181420();
    GsPkt_BeginAD_3_001545D0();
    GsPkt_SetReg_3_001543E0(0x42, 0x44);
    GsPkt_Flush_1_001544C0();
}

/* Notify_DrawItemGet_0_0019F050 */
void Notify_DrawItemGet_0_0019F050(void) {
    C c;
    s8 buf[0x100] = {0};
    s32 id;
    s16 v;
    E_Notify_DrawItemGet_0_0019F050 *e;
    u8 *q;
    s16 r;

    c.w = 0x80808080;
    c.b[3] = (s32)Msg_GetAlpha_0_0018B110();
    Notify_DrawText(320.0f, 150.0f, 1.1f, (Msg_GetText_2_00195B10(0x92)), 1, (Col *)&c);
    Notify_DrawText(320.0f, 180.0f, 1.1f, (DbItem_Find_1_0019D510(gShopBss_004A3310[0])), 1, (Col *)&c);
    sprintf(buf, Msg_GetText_2_00195B10(0x9E));
    Notify_DrawText(250.0f, 210.0f, 1.0f, buf, 0, (Col *)&c);
    id = gShopBss_004A3310[0];
    v = 0;
    e = Item_GetTable_1_001AFC90();
    q = Inventory_GetEntry_1_001CC3F0(id);
    if (id == -1) {
        r = -1;
    } else {
        switch (e[id].xA) {
        case 1:
            v = e[id].x3D;
            break;
        case 2:
            v = e[id].x3D;
            break;
        }
        if (q[0] <= 0) {
            r = (100 - q[0]) * (v / 5) * 2;
        } else {
            r = (100 - q[0]) * (v / 5);
        }
    }
    sprintf(buf, gNotifyRodata_001FD698, r);
    Notify_DrawText(340.0f, 210.0f, 1.0f, buf, 0, (Col *)&c);
    strcpy(buf, (Msg_GetText_2_00195B10(0x9D)));
    Notify_DrawText(320.0f, 240.0f, 1.0f, buf, 1, (Col *)&c);
}

/* Notify_DrawItemName_0_0019F310 */

void Notify_DrawItemName_0_0019F310(void) {
    s8 buf[0x100] = {0};
    union { u32 w; s8 b[4]; } col;

    col.w = 0x80808080;
    col.b[3] = Msg_GetAlpha_0_0018B110();
    Notify_DrawText(320.0f, 150.0f, 1.1f, (void *)((s32)Msg_GetText_2_00195B10(0x91)), 1, (Col *)&col);
    Notify_DrawText(320.0f, 180.0f, 1.1f, (void *)((s32)DbItem_Find_1_0019D510(gShopBss_004A3310[0])), 1, (Col *)&col);
    strcpy(buf, (void *)((s32)Msg_GetText_2_00195B10(0x9D)));
    Notify_DrawText(320.0f, 220.0f, 1.0f, buf, 1, (Col *)&col);
}

/* Notify_DrawItemCount_0_0019F410 */

void Notify_DrawItemCount_0_0019F410(void) {
    Buf buf = {0};
    Col col;

    col.w = 0x80808080;
    col.b[3] = (s32)Msg_GetAlpha_0_0018B110();
    Text_Draw_2_001875C0(DbItem_Find_1_0019D510((u16)((s16 *)gShopBss_004A3310)[0]), 1, col.w, 320.0f, 150.0f, 1.1f);
    sprintf((s8 *)&buf, Msg_GetText_2_00195B10(0x9A));
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 250.0f, 180.0f, 1.0f);
    sprintf((s8 *)&buf, gNotifyRodata_001FD6A0, ((Ent4 *)Inventory_GetSlot_1_001A97D0(((s16 *)gShopBss_004A3310)[0]))->x4);
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 330.0f, 180.0f, 1.0f);
    sprintf((s8 *)&buf, Msg_GetText_2_00195B10(0x98));
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 250.0f, 210.0f, 1.0f);
    sprintf((s8 *)&buf, gNotifyRodata_001FD6A0, ((Ent *)Inventory_GetEntry_1_001CC3F0(((s16 *)gShopBss_004A3310)[0]))->x2);
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 330.0f, 210.0f, 1.0f);
    sprintf((s8 *)&buf, Msg_GetText_2_00195B10(0x99));
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 250.0f, 240.0f, 1.0f);
    sprintf((s8 *)&buf, gNotifyRodata_001FD6A0, D_004A3312[0]);
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 330.0f, 240.0f, 1.0f);
    Ui_DrawGauge_0_00182EF0(200, 240, 400, 240, 0.0f, 0.0f, Msg_GetAlpha_0_0018B110());
    strcpy(&buf, (Msg_GetText_2_00195B10(0x9B)));
    Text_Draw_2_001875C0((s8 *)&buf, 1, col.w, 320.0f, 270.0f, 1.0f);
}

/* Notify_DrawItemCountB_0_0019F690 */

void Notify_DrawItemCountB_0_0019F690(void) {
    Buf buf = {0};
    Col col;

    col.w = 0x80808080;
    col.b[3] = (s32)Msg_GetAlpha_0_0018B110();
    Text_Draw_2_001875C0(DbItem_Find_1_0019D510((u16)((s16 *)gShopBss_004A3310)[0]), 1, col.w, 320.0f, 160.0f, 1.1f);
    sprintf((s8 *)&buf, Msg_GetText_2_00195B10(0x98));
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 250.0f, 190.0f, 1.0f);
    sprintf((s8 *)&buf, gNotifyRodata_001FD6A0, ((Ent *)Inventory_GetEntry_1_001CC3F0(((s16 *)gShopBss_004A3310)[0]))->x2);
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 330.0f, 190.0f, 1.0f);
    sprintf((s8 *)&buf, Msg_GetText_2_00195B10(0x9A));
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 250.0f, 220.0f, 1.0f);
    sprintf((s8 *)&buf, gNotifyRodata_001FD6A0, D_004A3312[0]);
    Text_Draw_2_001875C0((s8 *)&buf, 0, col.w, 330.0f, 220.0f, 1.0f);
    Ui_DrawGauge_0_00182EF0(200, 220, 400, 220, 0.0f, 0.0f, Msg_GetAlpha_0_0018B110());
    strcpy(&buf, (Msg_GetText_2_00195B10(0x9B)));
    Text_Draw_2_001875C0((s8 *)&buf, 1, col.w, 320.0f, 250.0f, 1.0f);
}

/* Notify_DrawGold_0_0019F890 */

void Notify_DrawGold_0_0019F890(void) {
    C col;
    s8 buf[0x100];
    s32 id;
    u8 *base;
    s16 v;

    col.w = 0x80808080;
    col.b[3] = (s32)Msg_GetAlpha_0_0018B110();
    Notify_DrawText(320.0f, 160.0f, 1.1f, (DbItem_Find_1_0019D510(gShopBss_004A3310[0])), 1, (Col *)&col);
    id = gShopBss_004A3310[0];
    base = (u8 *)Item_GetTable_1_001AFC90();
    if (((u8 *)Inventory_GetSlot_1_001A97D0((s16)id))[5] == 2) {
        v = 5;
    } else if ((s32)*(u8 *)Inventory_GetEntry_1_001CC3F0(id) <= 0) {
        v = 1;
    } else {
        v = (base + id * 0x90)[7];
    }
    sprintf(buf, gNotifyRodata_001FD6A8, v);
    Notify_DrawText(320.0f, 190.0f, 1.0f, buf, 1, (Col *)&col);
    strcpy(buf, (void *)((s32)Msg_GetText_2_00195B10(0x9C)));
    Notify_DrawText(320.0f, 220.0f, 1.0f, buf, 1, (Col *)&col);
}

/* Notify_DrawItemGold_0_0019FA00 */

void Notify_DrawItemGold_0_0019FA00(void) {
    C c;
    s8 buf[0x100];
    s32 id;
    E_Notify_DrawItemGold_0_0019FA00 *e;
    s16 v;

    c.w = 0x80808080;
    c.b[3] = (s32)Msg_GetAlpha_0_0018B110();
    Notify_DrawText(330.0f, 140.0f, 1.1f, (DbItem_Find_1_0019D510(gShopBss_004A3310[0])), 1, (Col *)&c);
    sprintf(buf, Msg_GetText_2_00195B10(0x96));
    Notify_DrawText(250.0f, 170.0f, 1.0f, buf, 0, (Col *)&c);
    sprintf(buf, gNotifyRodata_001FD6A0, (s16)((Q *)Inventory_GetSlot_1_001A97D0((s16)gShopBss_004A3310[0]))->x2);
    Notify_DrawText(330.0f, 170.0f, 1.0f, buf, 0, (Col *)&c);
    sprintf(buf, Msg_GetText_2_00195B10(0x98));
    Notify_DrawText(250.0f, 200.0f, 1.0f, buf, 0, (Col *)&c);
    sprintf(buf, gNotifyRodata_001FD6A0, ((Q *)Inventory_GetEntry_1_001CC3F0(gShopBss_004A3310[0]))->x2);
    Notify_DrawText(330.0f, 200.0f, 1.0f, buf, 0, (Col *)&c);
    sprintf(buf, Msg_GetText_2_00195B10(0x97));
    Notify_DrawText(220.0f, 230.0f, 1.0f, buf, 0, (Col *)&c);
    sprintf(buf, gNotifyRodata_001FD6A0, D_004A3312[0]);
    Notify_DrawText(300.0f, 230.0f, 1.0f, buf, 0, (Col *)&c);
    id = gShopBss_004A3310[0];
    e = Item_GetTable_1_001AFC90();
    if (((Q *)Inventory_GetSlot_1_001A97D0((s16)id))->x5 == 2) {
        v = 5;
    } else {
        v = e[id].x6;
    }
    sprintf(buf, gNotifyRodata_001FD6A8, D_004A3312[0] * v);
    Notify_DrawText(355.0f, 230.0f, 1.0f, buf, 0, (Col *)&c);
    Ui_DrawGauge_0_00182EF0(0xB4, 0xE6, 0x1B8, 0xE6, 0.0f, 0.0f, Msg_GetAlpha_0_0018B110());
    strcpy(buf, (Msg_GetText_2_00195B10(0x9B)));
    Notify_DrawText(320.0f, 260.0f, 1.0f, buf, 1, (Col *)&c);
}

/* .data */
#pragma explicit_zero_data on
V gPauseMenuOpenData_001F3200[0x1] __attribute__((section(".data"))) __attribute__((aligned(16))) = { { .w = { 0, 0, 0x44200000, 0x43e00000 } } };
V gPauseMenuOpenData_001F3210[0x1] __attribute__((section(".data"))) __attribute__((aligned(16))) = { { .w = { 0, 0, 0x43000000, 0x43000000 } } };

/* .rodata */
#pragma explicit_zero_data on
s8 gNotifyRodata_001FD698[0x8] __attribute__((section(".rodata"))) __attribute__((aligned(8))) = "%d\000\000\000\000\000\000";
s8 gNotifyRodata_001FD6A0[0x8] __attribute__((section(".rodata"))) __attribute__((aligned(8))) = { -0x7f, 0x7e, 0x20, 0x25, 0x64, 0, 0, 0 };
s8 gNotifyRodata_001FD6A8[0x8] __attribute__((section(".rodata"))) __attribute__((aligned(8))) = { -0x7e, 0x62, 0x20, 0x25, 0x64, 0, 0, 0 };

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/shop_bss_004A3310.c): gNotifyBss_004A3324 */
s32 gNotifyBss_004A3324[0x1];
#endif
