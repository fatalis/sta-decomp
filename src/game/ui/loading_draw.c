#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"

static void Loading_DrawText(UiSpriteDraw *a0, s32 a1, s32 a2);
void Color_Pulse(f32, UiColor *);

void Loading_DrawFrame(MenuEvent *ev) {
    u32 i;
    UiList *l;
    UiSpriteGroup *b;

    l = MenuLayout_Get(0)->lists[12];
    b = MenuLayout_GetGroups(0);
    for (i = 0; i < l->count; i++) {
        Ui_DrawList(&l->elems[i], &b[l->elems[i].group], Loading_DrawText, 0);
    }
    Menu_DrawBackground(0);
    Ui_BeginSprites();
}

static void Loading_DrawText(UiSpriteDraw *a0, s32 a1, s32 a2) {
    Mtx2 t = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor col;

    t.x = a0->x;
    t.y = a0->y;
    a0->color.w = 0xA0A0A0A0;
    a0->color.b[3] = 0x80;
    if (a2 == 100) {
        col.w = 0x80808080;
        Text_Draw(a0->left, a0->top,
                "\x82\x6D\x82\x6E\x82\x76 \x82\x6B\x82\x6E\x82\x60\x82\x63\x82\x68\x82\x6D\x82\x66",
                1, col, 1.0f);
    } else if (a1 != 0) {
        col.w = 0x80808080;
        col.b[3] = 0x30;
        Color_Pulse(hud_draw_sbss_002020D4, &col);
        Ui_DrawSprite(a0->tex, a0->rect.f, a0->uv.v, &col, &t, a2);
    } else {
        Ui_DrawSprite(a0->tex, a0->rect.f, a0->uv.v, &a0->color, &t, a2);
    }
}
