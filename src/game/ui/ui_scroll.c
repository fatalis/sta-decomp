#include "common.h"
#include "game/ui.h"
extern f32 gUiScrollSdata_00201CD0;

/* Ui_Nop_2_00180F40 */
void Ui_Nop_2_00180F40(void) {

}

/* Ui_SetScrollSpeed_0_00180F50 */
void Ui_SetScrollSpeed_0_00180F50(f32 fparg0) {
    gUiScrollSdata_00201CD0 = 4.266667f * (fparg0 / 30.0f);
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sdata.c): gUiScrollSdata_00201CD0 */
f32 gUiScrollSdata_00201CD0 = 16.0f;
#endif
