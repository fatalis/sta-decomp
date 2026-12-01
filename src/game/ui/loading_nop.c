#include "game/ui.h"

/* Both paths finish the callback. MWCC retains the state load and constant. */
void Loading_Nop(MenuEvent *ev) {
    if (ev->event == 0x16) {
        return;
    }
}
