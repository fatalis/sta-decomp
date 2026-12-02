#include "game/input_port.h"

s32 Pad_RequestAnalog(s32 port, s32 slot, s32 lock) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if (!(pad->flags & 1)) {
        return 0;
    }
    pad->lock = lock;
    pad->req_mode = 1;
    return 1;
}
