#include "game/ee.h"

void GsText_SetScaleUniform(f32 size) {
    Vec2 scale;

    size /= gs_text->font->height;
    scale.x = size;
    scale.y = size;
    GsText_SetScale(&scale);
}
