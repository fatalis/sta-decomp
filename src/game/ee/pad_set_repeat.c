#include "game/input_port.h"

void Pad_SetRepeat(s32 port, s32 slot, u16 mask, u16 delay, u16 interval) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];
    s32 i;

    pad->repeat_mask |= mask;
    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            pad->repeat[i].delay = delay;
            pad->repeat[i].interval = interval;
            pad->repeat[i].count = 0;
            pad->repeat[i].state = 0;
        }
    }
}
