#include "game/ee.h"

void GsText_SetPos(f32 *pos) {
    if (pos != NULL) {
        gs_text_style->pos.x = pos[0];
        gs_text_style->pos.y = pos[1];
    }
}
