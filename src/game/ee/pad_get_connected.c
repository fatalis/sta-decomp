#include "game/input_port.h"

s32 Pad_GetConnected(s32 i, s32 j) {
    return pad_state.ports[i * 4 + j].mode;
}
