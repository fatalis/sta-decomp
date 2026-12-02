#include "game/input_port.h"

u8 Pad_GetMode(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].mode;
}
