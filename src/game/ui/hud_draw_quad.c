#include "sdk/string.h"
#include "game/gfx.h"
#include "game/texture.h"

void Hud_DrawQuad(s32 a, s32 b, s32 c, s32 d, u32 col, s32 f, Texture *t) {
    SpriteRect s;

    memset(&s, 0, 0x50);
    s.color = col;
    s.gouraud = 1;
    s.textured = 0;
    s.blend = f;
    s.x0 = ((s16)a + 0x800) << 4;
    s.y0 = ((s16)b + 0x800) << 4;
    s.z0 = -1;
    s.x1 = ((s16)c + 0x800) << 4;
    s.y1 = ((s16)d + 0x800) << 4;
    s.z1 = -1;
    s.u0 = 0;
    s.v0 = 0;
    if (t) {
        s.u1 = 1 << t->tex0.TW << 4;
        s.v1 = 1 << t->tex0.TH << 4;
        s.textured = 1;
        Tex_Bind(t);
    }
    Draw_Sprite(&s);
}
