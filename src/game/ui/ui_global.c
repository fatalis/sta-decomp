#include "common.h"
#include "game/ui_types.h"
#include "game/ui.h"

void Ui_SetPool(MemPool *pool) {
    ui_pool = pool;
}

void Ui_DrawElemWrap(UiElem *e, UiSpriteGroup *g) {
    Ui_DrawElem(e, g);
}

void Ui_DrawList(UiElem *elem, UiSpriteGroup *group, UiDrawProc *fn, s32 arg) {
    UiColor col;
    Qword rect;
    UiSpriteDraw sprite_draw;
    u32 i;
    UiSprite *sprite;
    f32 sx;
    f32 sy;
    f32 v;
    u8 cg;
    u8 cb;
    u8 cr;
    u8 ca;

    for (i = 0; i < group->count; i++) {
        cg = elem->color.b[1];
        cb = elem->color.b[2];
        cr = elem->color.b[0];
        ca = elem->color.b[3];
        col.c.r = (cr >> 1) | (cr >= 0x80);
        col.c.g = (cg >> 1) | (cg >= 0x80);
        col.c.b = (cb >> 1) | (cb >= 0x80);
        col.c.a = (ca >> 1) | (ca >= 0x80);
        sprite = &group->sprites[i];
        sx = elem->scale_x;
        sy = elem->scale_y;
        v = sx * (sprite->rect[0] * elem->zoom_x);
        rect.f[0] = v + elem->ofs_x;
        v = sy * (sprite->rect[1] * elem->zoom_y);
        rect.f[1] = v + elem->ofs_y;
        v = sx * (sprite->rect[2] * elem->zoom_x);
        rect.f[2] = v + elem->ofs_x;
        v = sy * (sprite->rect[3] * elem->zoom_y);
        rect.f[3] = v + elem->ofs_y;
        sprite_draw.unk_20 = 1.0f;
        sprite_draw.unk_24 = 1.0f;
        sprite_draw.x = elem->x;
        sprite_draw.y = elem->y;
        sprite_draw.left = rect.f[0] + elem->x;
        sprite_draw.top = rect.f[1] + elem->y;
        sprite_draw.tex = group->sprites[i].tex;
        sprite_draw.uv = group->sprites[i].uv;
        sprite_draw.rect = rect;
        sprite_draw.color = col;
        fn(&sprite_draw, elem->id, group->sprites[i].mode, arg);
    }
}

MemPool *ui_pool;
