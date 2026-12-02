#include "sdk/string.h"
#include "game/gfx.h"
#include "game/texture.h"

void Hud_DrawQuad(s32 x0, s32 y0, s32 x1, s32 y1, u32 col, s32 blend, Texture *tex) {
    SpriteRect rect;

    memset(&rect, 0, sizeof(rect));
    rect.color = col;
    rect.gouraud = 1;
    rect.textured = 0;
    rect.blend = blend;
    rect.x0 = ((s16)x0 + 0x800) << 4;
    rect.y0 = ((s16)y0 + 0x800) << 4;
    rect.z0 = -1;
    rect.x1 = ((s16)x1 + 0x800) << 4;
    rect.y1 = ((s16)y1 + 0x800) << 4;
    rect.z1 = -1;
    rect.u0 = 0;
    rect.v0 = 0;
    if (tex) {
        rect.u1 = 1 << tex->tex0.TW << 4;
        rect.v1 = 1 << tex->tex0.TH << 4;
        rect.textured = 1;
        Tex_Bind(tex);
    }

    Draw_Sprite(&rect);
}
