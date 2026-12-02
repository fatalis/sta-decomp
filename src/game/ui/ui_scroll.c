#include "game/ui.h"

void Ui_Nop(void) {}

void Ui_SetScrollSpeed(f32 speed) {
    ui_scroll_speed = 4.266667f * (speed / 30.0f);
}

f32 ui_scroll_speed = 16.0f;
