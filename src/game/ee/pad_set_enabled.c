#include "game/input_port.h"

void Pad_SetEnabled(s32 port, s32 slot, u8 on) {
    pad_state.ports[port * 4 + slot].unk_182 = on;
}
