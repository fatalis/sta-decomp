#include "game/ee.h"

void GsText_SetClip(f32 left, f32 right, f32 top, f32 bottom) {
    gs_text_style->clip_left = left;
    gs_text_style->clip_top = top;
    gs_text_style->clip_right = right;
    gs_text_style->clip_bottom = bottom;
}
