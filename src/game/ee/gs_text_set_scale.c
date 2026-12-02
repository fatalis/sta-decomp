#include "game/ee.h"

void GsText_SetScale(Vec2 *scale) {
    gs_text_style->scale_x = scale->x;
    gs_text_style->scale_y = scale->y;
}
