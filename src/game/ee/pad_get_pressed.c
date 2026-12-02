#include "game/input_port.h"

u16 Pad_GetPressed(s32 i, s32 j) {
    return pad_state.ports[i * 4 + j].rec.pressed;
}
