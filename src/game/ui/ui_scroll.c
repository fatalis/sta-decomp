#include "game/data.h"

void Ui_Nop(void) {

}

void Ui_SetScrollSpeed(f32 fparg0) {
    gUiScrollSdata_00201CD0 = 4.266667f * (fparg0 / 30.0f);
}
