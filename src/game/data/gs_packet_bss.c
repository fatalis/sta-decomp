#include "common.h"

/* bss_002F15C0: the game's .bss from 0x002F15C0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: draw, game_main, gfx_upload, gs_packet, gs_packet_end,
   hud_warning, lightning, mdl_clip_frustum, model_layer, player, screen_fx,
   sound_emitter, text_0016C350.s */

s32 gGameMainBss_002F194C[0x1];
s32 gGameMainBss_002F1948[0x1];
u32 gGameMainBss_002F1944[0x1];
u8 gGameMainBss_002F1940[0x4];
u8 gGameMainBss_002F1900[0x40];
u8 gGameMainBss_002F18C0[0x40];
u8 gGameMainBss_002F1880[0x40];
u8 gGameMainBss_002F1840[0x40];
u8 gGameMainBss_002F1800[0x40];
u8 gGameMainBss_002F17C0[0x40];
u8 gGameMainBss_002F1780[0x40];
u8 gGameMainBss_002F1740[0x40];
u8 gGameMainBss_002F1700[0x40];
u8 gSoundEmitterBss_002F16E4[0x1c] __attribute__((aligned(4))); /* also D_002F16E8 */
u8 gSoundEmitterBss_002F16E0[0x4];
u8 gSoundEmitterBss_002F16D8[0x8];
u8 gSoundEmitterBss_002F16D4[0x4];
u8 gSoundEmitterBss_002F16D0[0x4];
u8 gSoundEmitterBss_002F16C8[0x8];
u8 gSoundEmitterBss_002F16C4[0x4];
u8 gSoundEmitterBss_002F16C0[0x4];
u8 gGameMainBss_002F1694[0x2c] __attribute__((aligned(4))); /* also D_002F1698 */
f32 gGameMainBss_002F1690[0x1];
u8 gGameMainBss_002F1680[0x10];
u8 gGsPacketBss_002F1640[0x40];
u8 gGsPacketBss_002F1600[0x40];
u8 gMdlDrawWithOverlayBss_002F15E4[0x1c] __attribute__((aligned(4))); /* also D_002F15E8 */
u8 gMdlDrawWithOverlayBss_002F15E0[0x4];
u8 gMdlDrawWithOverlayBss_002F15D8[0x8];
u8 gMdlDrawWithOverlayBss_002F15D4[0x4];
u8 gMdlDrawWithOverlayBss_002F15D0[0x4];
u8 gMdlDrawWithOverlayBss_002F15C8[0x8];
u8 gMdlDrawWithOverlayBss_002F15C4[0x4];
u8 gMdlDrawWithOverlayBss_002F15C0[0x4] __attribute__((aligned(16)));
