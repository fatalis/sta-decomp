#include "game/ee.h"

void GsText_Print(u8 *sjis) {
    Sjis_ToWide(gs_text->wide_buf, 0x100, sjis, -1);
    GsText_DrawString(&gs_text_style->pos.x, gs_text->wide_buf);
}
