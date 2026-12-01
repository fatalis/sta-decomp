#include "game/ee.h"
extern GsTextStyle *gGsTextStyle_00201E60;

void GsText_SetPriority(s16 arg0) {
    gGsTextStyle_00201E60->x80 = arg0;
}
