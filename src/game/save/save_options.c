#include "game/save.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
u8 save_options_bss_004A4970[0x10];
SaveOptions option_image;

#pragma explicit_zero_data on

SaveOptions *option_data = &option_image;
s32 save_options_sdata_00201E04 = 0;
s32 save_options_sdata_00201E08[2] = { 0, 0 };
GameOptions *game_options = &option_image.options;
s32 save_options_sdata_00201E14 = 0;
s32 save_options_sdata_00201E18[2] = { 0, 0 };

#pragma explicit_zero_data reset

void Save_InitOptions(void) {
    Save_BuildOptions(&option_image);
}
