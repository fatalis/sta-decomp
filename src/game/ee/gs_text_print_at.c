#include "game/ee.h"

void GsText_PrintAt(f32 *pos, u8 *sjis) {
    Sjis_ToWide(gs_text->wide_buf, 0x100, sjis, -1);
    gs_text_style->line_x = pos[0];
    GsText_DrawString(pos, gs_text->wide_buf);
}
