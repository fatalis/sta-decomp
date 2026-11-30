#include "common.h"

/* bss_004AC970: the game's .bss from 0x004AC970, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: item_object, item_object_spawn, map */

u8 gMapBss_004B4B94[0x4];
u8 gMapBss_004B4B90[0x4];
s32 gItemObjectBss_004B4B88[0x2];
s32 *gItemObjectBss_004B4B84[0x1];
u8 gItemObjectBss_004B4B80[0x4];
s32 gItemObjectBss_004B4B7C[0x1];
s32 gItemObjectBss_004B4B78[0x1];
s32 gItemObjectBss_004B4B74[0x1];
s32 gItemObjectBss_004B4B70[0x1];
s32 gItemObjectBss_004B1770[0xd00];
u8 gItemObjectBss_004AE370[0x3400];
s32 gItemObjectBss_004AD670[0x340];
u8 gItemObjectBss_004AC970[0xd00] __attribute__((aligned(16)));
