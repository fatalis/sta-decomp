#include "game/ee.h"

void GsText_SetItalic(s32 on) {
    gs_text_style->attr.italic = on != 0;
}
