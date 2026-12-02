#include "game/ui.h"

void Loading_SetVisible(s32 visible) {
    option_sbss_00202130 = visible != 0;
}
