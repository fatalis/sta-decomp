#include "game/ee.h"

void GsText_ResetState(void) {
    gs_text_style->align = 0;
    gs_text_style->default_color = -1;
    gs_text_style->attr.color = -1;
    gs_text_style->pos.x = 0;
    gs_text_style->pos.y = 0;
    gs_text_style->scale_x = 1.0f;
    gs_text_style->scale_y = 1.0f;
    gs_text_style->ruby_scale_x = gs_text_reset_state_sdata_00201B80;
    gs_text_style->ruby_scale_y = gs_text_reset_state_sdata_00201B80;
    gs_text_style->attr.ruby = gs_text_style->attr.italic = gs_text_style->attr.bold = 0;
    gs_text_style->italic_slant = 3.0f;
    gs_text_style->line_x = 0;
    gs_text->queue_cursor = (GsTextPacket *)gs_text->queue_base;
    gs_text->queued = 0;
}
