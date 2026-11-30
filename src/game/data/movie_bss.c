#include "common.h"

/* bss_004BDF34: the game's .bss from 0x004BDF34, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: map_sheet, movie, text_001E8C50.s */

u8 gMovieBss_004BE0D0[0x10];
u8 gMovieBss_004BE0A8[0x28] __attribute__((aligned(4))); /* also D_004BE0AC */
u8 gMovieBss_004BE090[0x18];
u8 gMovieBss_004BE080[0x10];
u8 gMovieBss_004BE040[0x40];
s32 gMovieBss_004BE030[0x4];
s32 gMovieBss_004BE020[0x4];
s32 gMovieBss_004BE010[0x4];
u32 gMovieBss_004BE000[0x4];
u8 gMovieBss_004BDFF0[0x10]; /* also D_004BDFF4 */
s32 gMovieBss_004BDFE8[0x2];
u8 gMovieBss_004BDFE4[0x4];
u8 gMovieBss_004BDFE0[0x4];
u8 gMovieBss_004BDFDC[0x4];
u8 gMovieBss_004BDFD8[0x4];
u8 gMovieBss_004BDFD0[0x8];
u8 gMovieBss_004BDF40[0x90];
s32 gMovieBss_004BDF38[0x2];
s32 gMovieBss_004BDF34[0x1];
