#include "game/input_port.h"
#include "game/input.h"

void Input_Poll(void) {
    s32 port;

    Pad_UpdateAll();
    port = 0;
    do {
        Pad_SetEnabled(port, 0, 1);
        Input_Update(port);
        port += 1;
    } while ((u32)port < 2U);
}
