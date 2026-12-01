#include "game/ee.h"
extern GsTextStyle *gGsTextStyle_00201E60;

void GsText_SetFlagC(s32 arg0) {
    gGsTextStyle_00201E60->x58 = (s32) (arg0 != 0);
}
