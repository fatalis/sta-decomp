#include "game/ee.h"
extern GsTextState *gGsText_00201E5C;
extern s32 gGsTextStyle_00201E60;

void GsText_PrintId(s32 arg0) {
    Sjis_ToWide(gGsText_00201E5C->x134, 0x100, (u32) arg0, -1);
    GsText_DrawString(gGsTextStyle_00201E60 + 0x10, (u16 *) gGsText_00201E5C->x134);
}
