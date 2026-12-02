#include "game/ee.h"
#include "sdk/string.h"

void GsText_Init(s32 heap, u8 auto_flush, u16 wide_len) {
    gs_text_heap = heap;
    gs_text = GsText_Alloc(sizeof(GsTextState), 0);
    gs_text_style = GsText_Alloc(sizeof(GsTextStyle), 0);
    memset(gs_text, 0, sizeof(GsTextState));
    memset(gs_text_style, 0, sizeof(GsTextStyle));
    if (wide_len != 0) {
        gs_text->wide_len = wide_len;
        gs_text->wide_buf = GsText_Alloc(wide_len * 2, 0);
    }
    gs_text->u.f.auto_flush = auto_flush;
    gs_text->u.f.b50 = 0;
    gs_text_style->line_x = 0;
    gs_text_style->clip_left = 0;
    gs_text_style->clip_top = 0;
    gs_text_style->clip_right = 640.0f;
    gs_text_style->clip_bottom = 448.0f;
    GsText_SetEscapeChar('#');
    GsText_SetFlag(1);
}
