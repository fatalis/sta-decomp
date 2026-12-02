#include "game/input_port.h"

void Pad_SetActBuffer(s32 port, s32 slot, u8 *src) {
    s32 i;
    u8 *dst = pad_state.ports[port * 4 + slot].act;

    for (i = 0; i < 6; i++) {
        *dst++ = src[i];
    }
}
