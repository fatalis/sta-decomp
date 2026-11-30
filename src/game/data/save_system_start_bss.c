#include "common.h"

/* bss_004BAA28: the game's .bss from 0x004BAA28, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: credits_alloc, credits_cb_draw_image, credits_cb_draw_sprites,
   credits_cb_draw_text, credits_load, credits_run, credits_set_speed,
   credits_setup, credits_step, glow_fx, map_se_load, map_se_stream,
   save_system_start, save_system_step, save_system_update, se, se_dma,
   se_flush, shop_menu, task_callback, task_find, task_step */

s32 gSeDmaBss_004BAA6C[0x1];
u8 gSeDmaBss_004BAA68[0x4];
s32 gSeDmaBss_004BAA64[0x1];
u8 gSeDmaBss_004BAA60[0x4];
s32 gSeDmaBss_004BAA58[0x2];
s32 gSeDmaBss_004BAA54[0x1];
u8 gSeDmaBss_004BAA50[0x4];
u8 gSeDmaBss_004BAA4C[0x4];
u8 gSeDmaBss_004BAA48[0x4];
s32 gSeDmaBss_004BAA44[0x1];
s32 gSeDmaBss_004BAA40[0x1];
u8 gSeDmaBss_004BAA34[0xc] __attribute__((aligned(4))); /* also D_004BAA36 */
s32 gSeDmaBss_004BAA30[0x1];
s32 gSeDmaBss_004BAA2C[0x1];
u8 gSeBss_004BAA28[0x4] __attribute__((aligned(8)));
