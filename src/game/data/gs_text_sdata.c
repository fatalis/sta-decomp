#include "common.h"
#include "game/core.h"
#include "game/ee.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/player.h"

#pragma explicit_zero_data on

s32 gs_text_alloc_sdata_00201E58 = 0;
GsTextState *gs_text_00201E5C = NULL;
GsTextStyle *gs_text_style_00201E60 = NULL;
u16 credits_cb_draw_text_sdata_00201E68[0x4] __attribute__((aligned(8))) = { 0, 0, 0, 0 };
