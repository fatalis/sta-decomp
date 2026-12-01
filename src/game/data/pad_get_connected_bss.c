#include "common.h"

/* bss_004A5A60: the game's .bss from 0x004A5A60, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: item_obj_save_state, item_object, item_object_spawn */

u8 map_state_bss_004AA440[0x2160];
u8 save_byte_bss_004A5A60[0x49e0];
