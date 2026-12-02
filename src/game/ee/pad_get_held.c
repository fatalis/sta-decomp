#include "game/input_port.h"

u16 Pad_GetHeld(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].rec.buttons;
}
