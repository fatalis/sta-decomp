#include "game/input_port.h"

u16 Pad_GetRepeated(s32 i, s32 j) {
    return pad_state.ports[i * 4 + j].rec.repeated;
}
