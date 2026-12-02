#include "game/input_port.h"

void Pad_RequestDigital(s32 port, s32 slot, s8 lock) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    pad->lock = lock;
    pad->req_mode = 0;
}
