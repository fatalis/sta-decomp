#include "game/input_port.h"

void Pad_ClearRepeat(s32 i, s32 j, u16 v) {
    PadPort *e = &pad_state.ports[i * 4 + j];

    e->repeat_mask &= ~v;
}
