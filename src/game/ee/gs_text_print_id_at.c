#include "game/ee.h"
extern GsTextState *gGsText_00201E5C;
extern f32 *gGsTextStyle_00201E60;

void GsText_PrintIdAt(f32 *arg0, s32 arg1) {
    Sjis_ToWide(gGsText_00201E5C->x134, 0x100, (u32) arg1, -1);
    *gGsTextStyle_00201E60 = *arg0;
    GsText_DrawString((u32) arg0, (u16 *) gGsText_00201E5C->x134);
}
