#include "game/input_port.h"

s32 Pad_GetReqState(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].req_state;
}
