#include "common.h"
extern s32 gFrameIncSdata_00201C80;
s32 Frame_IncCounter_1_0015C9E0(void) { return gFrameIncSdata_00201C80++; }

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sdata.c): gFrameIncSdata_00201C80 */
s32 gFrameIncSdata_00201C80 = 0x532525;
#endif
