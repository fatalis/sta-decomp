#include "common.h"

/* bss_004A5A60: the game's .bss from 0x004A5A60, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: item_obj_save_state, item_object, item_object_spawn */

u8 gMapStateBss_004AA440[0x2160];
u8 gSaveByteBss_004A5A60[0x49e0] __attribute__((aligned(16)));
