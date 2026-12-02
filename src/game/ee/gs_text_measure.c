#include "game/ee.h"

s32 GsText_Measure(u16 *text, f32 *width, f32 *height, s32 single_line) {
    f32 x;
    f32 y;
    GsTextAttr attr;
    u16 code;
    GsGlyph *glyph;

    y = 0.0f;
    x = y;
    *width = x;
    *height = x;
    y = (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
    attr = GsText_GetAttr();
    while ((code = *(text = GsText_ParseEscape(text, &attr))) != 0) {
        if (code == 10) {
            if (single_line) {
                return 1;
            }
            x = 0.0f;
            y += (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
        } else if (attr.ruby == 0) {
            glyph = GsText_FindGlyph(code);
            if (glyph) {
                x += (glyph->bearing + attr.bold) * gs_text_style->scale_x;
                x += glyph->advance * gs_text_style->scale_x;
                if (*width < x) {
                    *width = x;
                }
                if (*height < y) {
                    *height = y;
                }
            }
        }
        text++;
    }
    return 1;
}
