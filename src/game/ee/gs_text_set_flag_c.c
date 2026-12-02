#include "game/ee.h"

void GsText_SetRuby(s32 on) {
    gs_text_style->attr.ruby = on != 0;
}
