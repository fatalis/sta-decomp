#include "common.h"

/* bss_004BC2F0: the game's .bss from 0x004BC2F0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: credits_alloc, credits_cb_draw_image, credits_cb_draw_sprites,
   credits_cb_draw_text, credits_load, credits_run, credits_set_speed,
   credits_setup, credits_step, glow_fx, map_se_load, map_se_stream,
   save_system_start, save_system_step, save_system_update, se, se_dma,
   se_flush, shop_menu, task_callback, task_find, task_step */

u8 gCreditsLoadBss_004BC2F0[0x70] __attribute__((aligned(16)));
