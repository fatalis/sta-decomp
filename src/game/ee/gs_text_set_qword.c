#include "game/ee.h"

void GsText_SetQword(s32 i, s64 a, s64 b) {
    gs_text->tex[i].tex0 = a;
    gs_text->tex[i].tex1 = b;
}
