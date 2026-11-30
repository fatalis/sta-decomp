#include "common.h"

/* bss_004A3324: the game's .bss from 0x004A3324, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: hud_draw, inventory_sort, notify, shop, shop_draw, storage_draw */

u8 gShopDrawBss_004A4340[0x10];
u8 gShopDrawBss_004A4330[0x10];
s32 gShopDrawBss_004A3330[0x400];
u8 gShopBss_004A332C[0x4];
u8 gShopBss_004A3328[0x4];
s32 gNotifyBss_004A3324[0x1];
