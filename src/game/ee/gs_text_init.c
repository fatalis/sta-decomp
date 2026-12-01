#include "game/data.h"
#include "game/ee.h"
#include "sdk/string.h"
extern GsTextState *gGsText_00201E5C;
extern GsTextStyle *gGsTextStyle_00201E60;

void GsText_Init(s32 arg0, u8 arg1, u16 arg2) {
    gGsTextAllocSdata_00201E58 = arg0;
    gGsText_00201E5C = GsText_Alloc(0x138, 0);
    gGsTextStyle_00201E60 = GsText_Alloc(0x90, 0);
    memset(gGsText_00201E5C, 0, 0x138);
    memset(gGsTextStyle_00201E60, 0, 0x90);
    if (arg2 != 0) {
        gGsText_00201E5C->x130 = arg2;
        gGsText_00201E5C->x134 = GsText_Alloc(arg2 * 2, 0);
    }
    gGsText_00201E5C->u.f.b48 = arg1;
    gGsText_00201E5C->u.f.b50 = 0;
    gGsTextStyle_00201E60->x0 = 0;
    gGsTextStyle_00201E60->x70 = 0;
    gGsTextStyle_00201E60->x74 = 0;
    gGsTextStyle_00201E60->x78 = 640.0f;
    gGsTextStyle_00201E60->x7C = 448.0f;
    GsText_SetPriority(0x23);
    GsText_SetFlag(1);
}
