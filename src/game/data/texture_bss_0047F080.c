#include "common.h"

/* bss_004800C0: the game's .bss from 0x004800C0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: dma, fx_spawn, model_emit, model_load, sfx_all, sfx_system,
   tex_resident, text_00176FB0.s, text_001789E0.s, texture, texture_anim,
   texture_hash, vram_init */

u8 gTextureBss_004830F0[0x10]; /* also D_004830F4 */
s32 gTextureBss_004830EC[0x1];
s32 gTextureBss_004830E8[0x1];
s32 gTextureBss_004830E4[0x1];
s32 gTextureBss_004830E0[0x1];
u8 gTextureBss_004830DC[0x4]; /* also D_004830DE */
u8 gTextureBss_004830D8[0x4]; /* also D_004830DA */
u8 gTextureBss_004830D4[0x4]; /* also D_004830D6 */
u8 gTextureBss_004830D0[0x4]; /* also D_004830D2 */
u8 gTextureBss_004830CC[0x4]; /* also D_004830CE */
u8 gTextureBss_004830C8[0x4]; /* also D_004830CA */
u8 gTextureBss_004830C4[0x4];
u8 gTextureBss_004830C0[0x4];
u8 gTextureHashBss_00483090[0x30]; /* also D_004830AC */
u8 gTextureHashBss_004800DC[0x2fb4] __attribute__((aligned(4))); /* also D_004800DE, D_004800E2, D_004800EA, D_004800EE */
u8 gTextureHashBss_004800D0[0xc]; /* also D_004800D4 */
u8 gTextureHashBss_004800C8[0x8];
u8 gTextureHashBss_004800C0[0x8] __attribute__((aligned(16)));
