#include "game/ee.h"

s32 GsText_Measure(u16 *s, f32 *w, f32 *h, s32 single) {
    f32 x;
    f32 y;
    GsTextAttr attr;
    u16 c;
    GsGlyph *g;

    y = 0.0f;
    x = y;
    *w = x;
    *h = x;
    y = (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
    attr = GsText_GetAttr();
    while ((c = *(s = GsText_ParseEscape(s, &attr))) != 0) {
        if (c == 10) {
            if (single) {
                return 1;
            }
            x = 0.0f;
            y += (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
        } else if (attr.ruby == 0) {
            g = GsText_FindGlyph(c);
            if (g) {
                x += (g->bearing + attr.bold) * gs_text_style->scale_x;
                x += g->advance * gs_text_style->scale_x;
                if (*w < x) {
                    *w = x;
                }
                if (*h < y) {
                    *h = y;
                }
            }
        }
        s++;
    }
    return 1;
}
