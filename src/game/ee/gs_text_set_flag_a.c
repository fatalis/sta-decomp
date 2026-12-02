#include "game/ee.h"

void GsText_SetBold(s32 on) {
    gs_text_style->attr.bold = on != 0;
}
