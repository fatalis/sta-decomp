#include "game/input_port.h"

void Pad_StepRepeat(PadPort *pad) {
    s32 i;
    u16 bit;
    PadRepeat *rep;

    pad->rec.repeated = 0;
    for (i = 0; i < 16; i++) {
        bit = 1 << i;
        if (pad->repeat_mask & bit) {
            rep = &pad->repeat[i];
            if (!(pad->rec.buttons & bit)) {
                rep->state = 0;
            } else if (pad->rec.pressed & bit) {
                pad->rec.repeated |= bit;
                rep->state = 1;
                rep->count = rep->delay;
            } else if (--rep->count == 0) {
                pad->rec.repeated |= bit;
                rep->state = 2;
                rep->count = rep->interval;
            }
        }
    }
}
