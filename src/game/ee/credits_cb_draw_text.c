#include "game/ee.h"
#include "game/data.h"

void CreditsCb_DrawText(CreditsNode *node) {
    CreditsPen pos;
    CreditsPen t;
    u32 font;
    s32 align = 0;
    u16 *s;
    f32 w, h;
    u8 a;
    s32 i;
    s32 k;
    f32 f;

    t.x = node->u.text.pos.pt.x;
    t.y = node->u.text.pos.pt.y;
    pos = t;
    font = node->entry->u.text.font;
    if (font >= 3) {
        font = 2;
    }
    GsText_SetFont(credits_load_bss_004BC2F0.fonts[font]);
    GsText_SetQword(0, credits_load_bss_004BC2F0.tex0[font], credits_load_bss_004BC2F0.tex1[font]);
    GsText_Begin();
    switch (node->entry->align & 0xF) {
    case 0:
        align = 2;
        break;
    case 1:
        break;
    case 2:
        align = 1;
        break;
    }
    GsText_SetAlign((node->entry->align >> 4) ? align : (align | 4));
    GsText_SetLineSpacing(node->entry->u.text.line_spacing);
    s = node->data.text;
    if (*s != '\n') {
        h = w = 0.0f;
        GsText_Measure(s, &w, &h, 1);
        if (pos.x > 640.0f || pos.x + (s32)w < 0.0f || pos.y > 448.0f || pos.y + (s32)h < 0.0f) {
            GsText_DrawString(&pos.x, credits_cb_draw_text_sdata_00201E68);
        } else {
            Byte4 col = { node->u.text.color[0], node->u.text.color[1], node->u.text.color[2],
                node->u.text.color[3] };

            a = col.b[3];
            if (credits_load_bss_004BC2F0.speed != 0) {
                col.b[3] = a / (u8)(credits_load_bss_004BC2F0.speed + 1);
                GsText_SetColor(*(s32 *)&col);
                i = credits_load_bss_004BC2F0.speed - 1;
                if (i >= 0) {
                    f = credits_cb_draw_text_sdata_00201B90;
                    k = credits_load_bss_004BC2F0.speed + 1;
                    do {
                        {
                            CreditsPen u;

                            u.x = pos.x;
                            u.y = pos.y;
                            t = u;
                        }
                        if (!(i & 1)) {
                            t.y += (k / 2) * f;
                            GsText_DrawString(&t.x, s);
                        } else {
                            t.y -= (k / 2) * f;
                            GsText_DrawString(&t.x, s);
                        }
                        i--;
                        k--;
                    } while (i >= 0);
                }
                col.b[3] = a - col.b[3] * credits_load_bss_004BC2F0.speed;
            }
            GsText_SetColor(*(s32 *)&col);
            GsText_DrawString(&pos.x, s);
        }
        for (i = credits_load_bss_004BC2F0.speed - 1; i >= 0; i--) {
            if (i == 0) {
                node->u.text.trail[0] = *(CreditsPointBytes *)&pos;
            } else {
                /* trail[i] = trail[i - 1], spelled from the node: retail's loop steps one
                 * pointer from the node */
                *(CreditsPointBytes *)((u8 *)node + i * 8 + 0x40) =
                        *(CreditsPointBytes *)((u8 *)node + i * 8 + 0x38);
            }
        }
        GsText_GetPos(&credits_load_bss_004BC2F0.pen.x);
    } else {
        GsText_DrawString(&pos.x, s);
        GsText_GetPos(&credits_load_bss_004BC2F0.pen.x);
        credits_load_bss_004BC2F0.pen.x = pos.x;
    }
    GsText_End();
}
