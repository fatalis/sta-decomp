#include "game/ee.h"

void GsText_SetColor(u32 color) {
    gs_text_style->attr.color = color;
    gs_text_style->default_color = color;
}
