#include "game/ee.h"

void GsText_GetPos(f32 *pos) {
    pos[0] = gs_text_style->pos.x;
    pos[1] = gs_text_style->pos.y;
}
