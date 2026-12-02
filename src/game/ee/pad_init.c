#include "game/input_port.h"
#include "sdk/libpad.h"

s32 Pad_Init(s32 mode) {
    PadPort *pad;
    s32 i;

    pad_state.open[0] = 0;
    pad_state.open[1] = 0;
    pad = pad_state.ports;
    for (i = 0; i < 8; i++) {
        pad->rec.pressed = 0;
        pad->rec.repeated = 0;
        pad->repeat_mask = 0;
        pad->phase = 0;
        pad->type = 0;
        pad->mode = -1;
        pad->req_mode = -1;
        pad->lock = 0;
        pad->unk_182 = 0;
        pad++;
    }
    return scePadInit(mode);
}
