#include "common.h"

/* bss_004BAA28: the game's .bss from 0x004BAA28, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: credits_alloc, credits_cb_draw_image, credits_cb_draw_sprites,
   credits_cb_draw_text, credits_load, credits_run, credits_set_speed,
   credits_setup, credits_step, glow_fx, map_se_load, map_se_stream,
   save_system_start, save_system_step, save_system_update, se, se_dma,
   se_flush, shop_menu, task_callback, task_find, task_step */

u8 se_dma_bss_004BAA60[0x10];
u8 se_dma_bss_004BAA50[0x10];
s32 se_dma_bss_004BAA40[0x4];
s32 se_dma_bss_004BAA30[0x4];
s32 se_dma_bss_004BAA2C[0x1];
u8 se_bss_004BAA28[0x4];
