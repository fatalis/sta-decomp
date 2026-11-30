#include "common.h"

/* bss_002F1990: the game's .bss from 0x002F1990, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: gfx_upload, gs_packet, gs_packet_end, screen_fx,
   screen_fx_update */

u8 gGsPacketBss_002F19AC[0x4];
u8 gGsPacketBss_002F19A8[0x4];
u32 gGfxUploadBss_002F19A4[0x1];
u32 gGsPacketBss_002F19A0[0x1];
u32 gGsPacketBss_002F199C[0x1];
u8 gGsPacketBss_002F1998[0x4];
u8 gGsPacketBss_002F1994[0x4];
u8 gGsPacketBss_002F1990[0x4] __attribute__((aligned(16)));
