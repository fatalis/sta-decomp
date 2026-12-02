#include "game/input_port.h"

PadRecord *Pad_GetRecord(s32 port, s32 slot) {
    return &pad_state.ports[port * 4 + slot].rec;
}
