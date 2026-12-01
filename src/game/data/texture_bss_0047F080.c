#include "common.h"

/* bss_004800C0: the game's .bss from 0x004800C0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: dma, fx_spawn, model_emit, model_load, sfx_all, sfx_system,
   tex_resident, text_00176FB0.s, text_001789E0.s, texture, texture_anim,
   texture_hash, vram_init */

u8 texture_bss_004830F0[0x10]; /* also D_004830F4 */
s32 texture_bss_004830E0[0x4];
u8 texture_bss_004830D0[0x10];
u8 texture_bss_004830C0[0x10];
u8 texture_hash_bss_00483090[0x30]; /* also D_004830AC */
u8 texture_hash_bss_004800D0[0x2fc0];
u8 texture_hash_bss_004800C0[0x10];
