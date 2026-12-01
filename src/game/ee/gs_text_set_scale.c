#include "game/ee.h"
extern GsTextStyle *gGsTextStyle_00201E60;

void GsText_SetScale(void *arg0) {
    gGsTextStyle_00201E60->x30 = (f32) M2C_FIELD(arg0, f32 *, 0);
    gGsTextStyle_00201E60->x34 = (f32) M2C_FIELD(arg0, f32 *, 4);
}
