#include "common.h"

/* bss_004B4BB0: the game's .bss from 0x004B4BB0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: gs_packet, hud_draw_compass, hud_marker, map, map_area,
   map_load_area, player */

f32 gGfxBuildViewMatricesBss_004B4BD0[0x4];
s32 gMapBss_004B4BCC[0x1];
s32 gMapBss_004B4BC8[0x1];
s32 gMapBss_004B4BC4[0x1];
s32 gMapBss_004B4BC0[0x1];
u8 gMapBss_004B4BBC[0x4]; /* also D_004B4BBE */
s32 gMapBss_004B4BB8[0x1];
s32 gMapBss_004B4BB4[0x1];
s32 gMapBss_004B4BB0[0x1] __attribute__((aligned(16)));
