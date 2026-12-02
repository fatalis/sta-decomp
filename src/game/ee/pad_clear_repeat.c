#include "game/input_port.h"

void Pad_ClearRepeat(s32 port, s32 slot, u16 mask) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    pad->repeat_mask &= ~mask;
}
