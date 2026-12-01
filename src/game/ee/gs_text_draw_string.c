#include "game/ee.h"

typedef struct { u8 pad[8]; u16 height; } Font;

extern GsTextState *gGsText_00201E5C;
extern GsTextStyle *gGsTextStyle_00201E60;


#define AUTO_FLUSH (1ULL << 48)

s32 GsText_DrawString(f32 *pos, u16 *text)
{
    GsTextColor color;
    f32 width, height, line_height;
    u16 code;
    void *glyph;
    s32 result = 0;

    if (!(gGsText_00201E5C->u.d & AUTO_FLUSH) &&
        gGsText_00201E5C->u.h.b >= gGsText_00201E5C->x14) {
        return 0;
    }
    if (GsText_Begin() == -1) {
        return 0;
    }
    GsText_SetPos(pos);
    if (gGsTextStyle_00201E60->x5C & 4) {
        GsText_Measure(text, &width, &height, 0);
        gGsTextStyle_00201E60->x14 = (s32)(pos[1] - height * 0.5f);
    }
    if (gGsTextStyle_00201E60->x5C & 3) {
        GsText_Measure(text, &width, &height, 1);
        if (gGsTextStyle_00201E60->x5C & 1) {
            gGsTextStyle_00201E60->x10 = (s32)(pos[0] - width);
        } else if (gGsTextStyle_00201E60->x5C & 2) {
            gGsTextStyle_00201E60->x10 = (s32)(pos[0] - width * 0.5f);
        }
    }
    color = GsText_GetColor();
    line_height = (((Font *)gGsText_00201E5C->x28)->height + gGsTextStyle_00201E60->x64)
                * gGsTextStyle_00201E60->x34;

    while ((code = *(text = GsText_ParseEscape(text, color.v))) != 0) {
        GsText_SetColorQ(color.v);
        if (code == '\n') {
            gGsTextStyle_00201E60->x10 = gGsTextStyle_00201E60->x0;
            gGsTextStyle_00201E60->x14 += line_height;
            if (gGsTextStyle_00201E60->x5C & 3) {
                GsText_Measure(text + 1, &width, &height, 1);
                if (gGsTextStyle_00201E60->x5C & 1) {
                    gGsTextStyle_00201E60->x10 = (s32)(pos[0] - width);
                } else if (gGsTextStyle_00201E60->x5C & 2) {
                    gGsTextStyle_00201E60->x10 = (s32)(pos[0] - width * 0.5f);
                }
            }
        } else {
            glyph = GsText_FindGlyph(code);
            if (glyph) {
                result = GsText_EmitGlyph(glyph);
                if (result == 1) {
                    if (gGsText_00201E5C->u.d & AUTO_FLUSH) {
                        /* Keeping the successful result here reproduces the branch delay slots. */
                        result = 1;
                    } else if (gGsText_00201E5C->u.h.b >= gGsText_00201E5C->x14) {
                        break;
                    }
                }
            }
        }
        text++;
    }
    GsText_End();
    return result;
}
