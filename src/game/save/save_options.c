#include "game/save.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
u8 save_options_bss_004A4970[0x10];
SaveOptions option_image_004A4880;

#pragma explicit_zero_data on

SaveOptions *save_options_00201E00 = &option_image_004A4880;
s32 save_options_sdata_00201E04 = 0;
s32 save_options_sdata_00201E08[2] = { 0, 0 };
GameOptions *game_options_00201E10 = &option_image_004A4880.options;
s32 save_options_sdata_00201E14 = 0;
s32 save_options_sdata_00201E18[2] = { 0, 0 };

#pragma explicit_zero_data reset

void Save_InitOptions(void) {
    Save_BuildOptions(&option_image_004A4880);
}
