#include "game/input_port.h"

void Pad_SetRumbleSmall(s32 port, s32 slot, u16 level) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if (pad->unk_182) {
        pad->act[0] = level;
    }
}
