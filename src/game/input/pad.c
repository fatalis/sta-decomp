#include "game/input_port.h"
#include "game/input.h"

s32 Pad_AnyButtonPressed(void) {
    Input_Poll();

    return (input_ports[0].pressed &
                   (PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE | PAD_START)) != 0;
}
