#include "common.h"
#include "game/core.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/player.h"

#pragma explicit_zero_data on

f32 gs_text_ruby_scale_default = 0.3333333f;
f32 gs_text_subpixel_bias = 0.062499996f;
f32 credits_load_sdata_00201B88 = 16.666666f;
f32 credits_load_sdata_00201B8C = 33.333332f;

f32 credits_trail_spacing[0x1c] = { 0.79999995f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f };
