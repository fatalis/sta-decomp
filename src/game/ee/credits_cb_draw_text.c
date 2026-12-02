#include "game/ee.h"

void CreditsCb_DrawText(CreditsNode *node) {
    CreditsPen pos;
    CreditsPen ghost;
    u32 font;
    s32 align = 0;
    u16 *text;
    f32 w, h;
    u8 alpha;
    s32 i;
    s32 spread;
    f32 spacing;

    ghost.x = node->u.text.pos.pt.x;
    ghost.y = node->u.text.pos.pt.y;
    pos = ghost;
    font = node->entry->u.text.font;
    if (font >= 3) {
        font = 2;
    }
    GsText_SetFont(credits_state.fonts[font]);
    GsText_SetQword(0, credits_state.tex0[font], credits_state.tex1[font]);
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
    text = node->data.text;
    if (*text != '\n') {
        h = w = 0.0f;
        GsText_Measure(text, &w, &h, 1);
        if (pos.x > 640.0f || pos.x + (s32)w < 0.0f || pos.y > 448.0f || pos.y + (s32)h < 0.0f) {
            GsText_DrawString(&pos.x, credits_empty_text);
        } else {
            Byte4 col = { node->u.text.color[0], node->u.text.color[1], node->u.text.color[2],
                node->u.text.color[3] };

            alpha = col.b[3];
            if (credits_state.speed != 0) {
                col.b[3] = alpha / (u8)(credits_state.speed + 1);
                GsText_SetColor(*(s32 *)&col);
                i = credits_state.speed - 1;
                if (i >= 0) {
                    spacing = credits_trail_spacing;
                    spread = credits_state.speed + 1;
                    do {
                        {
                            CreditsPen base;

                            base.x = pos.x;
                            base.y = pos.y;
                            ghost = base;
                        }
                        if (!(i & 1)) {
                            ghost.y += (spread / 2) * spacing;
                            GsText_DrawString(&ghost.x, text);
                        } else {
                            ghost.y -= (spread / 2) * spacing;
                            GsText_DrawString(&ghost.x, text);
                        }
                        i--;
                        spread--;
                    } while (i >= 0);
                }
                col.b[3] = alpha - col.b[3] * credits_state.speed;
            }
            GsText_SetColor(*(s32 *)&col);
            GsText_DrawString(&pos.x, text);
        }
        for (i = credits_state.speed - 1; i >= 0; i--) {
            if (i == 0) {
                node->u.text.trail[0] = *(CreditsPointBytes *)&pos;
            } else {
                /* trail[i] = trail[i - 1], spelled from the node: retail's loop steps one
                 * pointer from the node */
                *(CreditsPointBytes *)((u8 *)node + i * 8 + 0x40) =
                        *(CreditsPointBytes *)((u8 *)node + i * 8 + 0x38);
            }
        }
        GsText_GetPos(&credits_state.pen.x);
    } else {
        GsText_DrawString(&pos.x, text);
        GsText_GetPos(&credits_state.pen.x);
        credits_state.pen.x = pos.x;
    }
    GsText_End();
}
