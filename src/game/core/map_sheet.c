#include "common.h"
#include "game/core.h"
#include "game/ui.h"
typedef union { u32 w; u8 b[4]; } Buf;
typedef struct {
    u8 pad0[0x14];
    f32 x14;
    f32 x18;
    u8 pad1C[0x10];
    f32 x2C;
    f32 x30;
    u8 pad34[0x8];
    union { u32 w; u8 b[4]; } c;
} S_MapSheet_Draw_0_001ED630;
typedef struct { s32 x0; s32 x4; s8 x8; s8 p9[3]; s8 xC; } S_MapSheet_Update_0_001ED740;
extern u8 gMapSheetBss_004BE0E0[];
extern s32 gMenuData_001F27B0[];
extern s32 gMenuData_001F27C0[];
extern s32 gMapSheetSdata_00201E78;
extern f32 gMapSheetSbss_00202404;
void MapSheet_Update_0_001ED740(S_MapSheet_Update_0_001ED740 *a);
void Menu_SetSubMode_0_0018A330(s32);
void Ui_DrawSpriteRotated_1_00182080(f32, s32, void *, void *, void *, s32);
void Ui_DrawWindow_0_00183650(void *);

/* MapSheet_Open_0_001ED620 */
void MapSheet_Open_0_001ED620(s32 arg0) {
    gMapSheetSdata_00201E78 = arg0;
    Menu_SetSubMode_0_0018A330(0x11);
}

/* MapSheet_Draw_0_001ED630 */
void MapSheet_Draw_0_001ED630(void) {
    Buf s;
    s.w = 0;
    s.b[3] = (s32)gMapSheetSbss_00202404 / 2.0f;
    Ui_DrawSpriteRotated_1_00182080(0.0f, 0, gMenuData_001F27B0, gMenuData_001F27C0, &s, 0);
    Ui_BeginSprites_1_00181420();
    ((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0)->x2C = 150.0f;
    ((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0)->x30 = 50.0f;
    ((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0)->x14 = 1.34f;
    ((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0)->x18 = 1.3f;
    ((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0)->c.w = 0x80FFFFFF;
    ((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0)->c.b[3] = (s32)gMapSheetSbss_00202404;
    Ui_DrawWindow_0_00183650((S_MapSheet_Draw_0_001ED630 *)gMapSheetBss_004BE0E0);
}

/* MapSheet_Update_0_001ED740 */
void MapSheet_Update_0_001ED740(S_MapSheet_Update_0_001ED740 *a) {
    Ui_LoadMapSheet_3_00183750(gMapSheetSdata_00201E78);
    a->xC = -0x11;
    if (a->x0 == 0x19) gMapSheetSbss_00202404 = 0.0f;
    if (a->x0 == 0x1E) a->xC = 0;
    if (a->x0 == 0x1C) {
        gMapSheetSbss_00202404 -= 8.0f;
        if (gMapSheetSbss_00202404 < 0.0f) gMapSheetSbss_00202404 = 0.0f;
    }
    if (a->x0 == 0x16) {
        gMapSheetSbss_00202404 += 8.0f;
        if (gMapSheetSbss_00202404 > 128.0f) gMapSheetSbss_00202404 = 128.0f;
        if ((a->x4 & 0x4000) || (a->x4 & 0x2000)) {
            a->x8 = 0x12;
            a->x4 = 0;
            a->x0 = 0x1A;
        }
    }
}

/* .bss */
u8 gMapSheetBss_004BE11C[0x4] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u8 gMapSheetBss_004BE110[0xc] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u8 gMapSheetBss_004BE10C[0x4] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u8 gMapSheetBss_004BE0F4[0x18] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u8 gMapSheetBss_004BE0E0[0x14] __attribute__((section(".bss"))) __attribute__((aligned(16)));

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sdata.c): gMapSheetSdata_00201E78 */
s32 gMapSheetSdata_00201E78 = -1;
/* data twins (src/game/data/sbss.c): gMapSheetSbss_00202404 */
f32 gMapSheetSbss_00202404;
#endif
