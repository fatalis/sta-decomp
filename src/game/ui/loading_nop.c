#include "game/ui.h"

void Loading_Nop(MenuEvent *ev) {
    if (ev->event == 0x16) {
        return;
    }
}
