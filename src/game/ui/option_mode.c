#include "common.h"
#include "game/ui.h"
extern u8 *gOptionModeSdata_00201E10;
u8 Option_GetMoveEffect_2_001A9440(void);
u8 Option_GetSeVolume_1_001A9480(void);
void Option_Load_1_001A94B0(s32 arg0);
void memcpy(s32, s32, s32);

/* Option_GetSoundMode_0_001A9430 */
u8 Option_GetSoundMode_0_001A9430(void) {
    return *gOptionModeSdata_00201E10;
}

/* Option_GetMoveEffect_2_001A9440 */

u8 Option_GetMoveEffect_2_001A9440(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 8);
}

/* Option_GetControlType_1_001A9450 */

u8 Option_GetControlType_1_001A9450(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 7);
}

/* Option_GetOutputMode_0_001A9460 */

u8 Option_GetOutputMode_0_001A9460(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 1);
}

/* Option_GetBgmVolume_1_001A9470 */

u8 Option_GetBgmVolume_1_001A9470(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 5);
}

/* Option_GetSeVolume_1_001A9480 */

u8 Option_GetSeVolume_1_001A9480(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 4);
}

/* Option_GetByte3_0_001A9490 */

u8 Option_GetByte3_0_001A9490(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 3);
}

/* Option_GetByte2_0_001A94A0 */

u8 Option_GetByte2_0_001A94A0(void) {
    return M2C_FIELD(gOptionModeSdata_00201E10, u8 *, 2);
}

/* Option_Load_1_001A94B0 */

void Option_Load_1_001A94B0(s32 arg0) {
    if (arg0 != 0) {
        memcpy((*(s32 *)&gOptionModeSdata_00201E10), arg0, 0x10);
    }
}

/* Option_Store_1_001A94E0 */

void Option_Store_1_001A94E0(void *p)
{
    if (p)
        memcpy((s32)p, (*(s32 *)&gOptionModeSdata_00201E10), 0x10);
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
extern u8 gOptionModeBss_004A48A0[];
/* data twins (src/game/data/sdata.c): gOptionModeSdata_00201E10 */
u8 *gOptionModeSdata_00201E10 = (u8 *)gOptionModeBss_004A48A0;
/* data twins (src/game/data/save_options_bss.c): gOptionModeBss_004A48A0 */
u8 gOptionModeBss_004A48A0[0xe0];
#endif
