#include "game/input_port.h"

void Pad_SetRumble(s32 port, s32 slot, u32 level_in) {
    u8 level = (u8)level_in;
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if (!pad->unk_182) {
        if (level) {
            pad->act[0] = 1;
        } else {
            pad->act[0] = 0;
        }
    }
    pad->act[1] = level;
}
