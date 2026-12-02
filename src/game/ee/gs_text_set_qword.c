#include "game/ee.h"

void GsText_SetQword(s32 idx, s64 tex0, s64 tex1) {
    gs_text->tex[idx].tex0 = tex0;
    gs_text->tex[idx].tex1 = tex1;
}
