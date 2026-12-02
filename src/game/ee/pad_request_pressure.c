#include "game/input_port.h"

/* mode == 1 with flags bit 2 clear, tested as one doubleword (only this spelling matches) */
typedef struct {
    u8 pad[0x178];
    u64 dw_178;
} PadPortWords;

s32 Pad_RequestPressure(s32 port, s32 slot) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if ((((PadPortWords *)pad)->dw_178 & 0xFF040000000000) == 0x1000000000000) {
        return 0;
    }
    pad->req_mode = 2;
    return 1;
}
