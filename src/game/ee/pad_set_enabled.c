#include "game/input_port.h"

void Pad_SetEnabled(s32 i, s32 j, u8 v) {
    pad_state.ports[i * 4 + j].unk_182 = v;
}
