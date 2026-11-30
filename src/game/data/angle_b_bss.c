#include "common.h"

/* bss_00270F40: the game's .bss from 0x00270F40, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: angle_b, cos_table, enemy_mgr_update, item_object, map,
   map_se_load, map_se_stream, task_all, task_run */

u8 gLoadBuf_00270F40[0x80000] __attribute__((aligned(16)));
