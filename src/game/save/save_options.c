#include "game/save.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
u8 save_options_bss_004A4970[0x10];
SaveOptions option_image_004A4880;

void Save_InitOptions(void) {
    Save_BuildOptions(&option_image_004A4880);
}
