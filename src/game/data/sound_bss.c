#include "common.h"

/* bss_00222B20: the game's .bss from 0x00222B20, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: ending_play, game_main, map_se_load, memory, sfx_system,
   snd_bank_iop_transfer_b, sound, sound_bank_load, sound_bank_step,
   sound_emitter, sound_start, ui_anim */

u8 gSoundBankLoadBss_0022EC40[0x10];
u8 gSoundBankLoadBss_0022EC20[0x20];
s32 gSoundBankLoadBss_0022EC10[0x4];
Vec gSoundBankLoadBss_0022EC00[0x1];
s32 gSoundBankLoadBss_0022EBE0[0x8];
u8 gSoundBankLoadBss_0022EBD0[0x10];
u8 gSoundBankLoadBss_0022EBC0[0x10];
u8 gSoundBankLoadBss_0022EB40[0x80];
u8 gSoundBankLoadBss_0022CBC0[0x1f80];
u8 gSoundBankLoadBss_00222BC0[0xa000];
s32 gSoundBankLoadBss_00222B80[0x10];
s32 gSoundBankLoadBss_00222B70[0x4];
s32 gSoundBankLoadBss_00222B60[0x4];
u8 gSoundBankLoadBss_00222B50[0x10];
u8 gSoundBankLoadBss_00222B20[0x30];
