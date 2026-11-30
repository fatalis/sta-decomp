#include "common.h"
#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/ui_types.h"
typedef struct { u32 n; UiElem *e; } L;
typedef struct { L *l[13]; } G;
SpriteRect gLoadingDrawData_001F2A70[0x1] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
void Loading_DrawText_2_0018E320(s8 *a0, s32 a1, s32 a2);
G* MenuLayout_Get_1_00189050(s32 i);
u8* MenuLayout_GetSub_1_00189020(s32 i);
void Ui_DrawList_1_001829B0(UiElem *e, u8 *p, void (*f)(void), s32 d);
void Text_Draw_2_001875C0(f32, f32, f32, s32, s32, u32);
void Color_Pulse_1_00187960(f32, UiColor *);
void Ui_DrawSprite_2_00181680(s32, s8 *, s8 *, void *, SpriteRect *, s32);

/* Loading_DrawFrame_0_0018E270 */

void Loading_DrawFrame_0_0018E270(void)
{
    u32 i;
    L *l;
    u8 *b;
    l = MenuLayout_Get_1_00189050(0)->l[12];
    b = MenuLayout_GetSub_1_00189020(0);
    for (i = 0; i < l->n; i++)
        Ui_DrawList_1_001829B0(&l->e[i], b + l->e[i].x0i * 8, Loading_DrawText_2_0018E320, 0);
    Menu_DrawBackground_0_00187B20(0);
    Ui_BeginSprites_1_00181420();
}

/* Loading_DrawText_2_0018E320 */
const s8 D_001FCDF0[0x18] = { -0x7e, 0x6d, -0x7e, 0x6e, -0x7e, 0x76, 0x20, -0x7e, 0x6b, -0x7e, 0x6e, -0x7e, 0x60, -0x7e, 0x63, -0x7e, 0x68, -0x7e, 0x6d, -0x7e, 0x66 };

void Loading_DrawText_2_0018E320(s8 *a0, s32 a1, s32 a2) {
    SpriteRect t;
    UiColor col;

    t = gLoadingDrawData_001F2A70[0];
    t.x10 = *(f32 *)(a0 + 0x30);
    t.x14 = *(f32 *)(a0 + 0x34);
    *(u32 *)(a0 + 0x2C) = 0xA0A0A0A0;
    *(u8 *)(a0 + 0x2F) = 0x80;
    if (a2 == 100) {
        col.x0 = 0x80808080;
        Text_Draw_2_001875C0(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 1.0f, (s32)D_001FCDF0, 1, col.x0);
    } else if (a1 != 0) {
        col.x0 = 0x80808080;
        col.x0c[3] = 0x30;
        Color_Pulse_1_00187960(gHudDrawSbss_002020D4, &col);
        Ui_DrawSprite_2_00181680(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, &col, &t, a2);
    } else {
        Ui_DrawSprite_2_00181680(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, a0 + 0x2C, &t, a2);
    }
}

