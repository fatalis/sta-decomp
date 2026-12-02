#include "game/input_port.h"
#include "sdk/libpad.h"

s32 Pad_Read(PadPort *pad, s32 port, s32 slot) {
    PadRecord rec;
    s32 old_type;

    old_type = pad->type;
    if (scePadRead(port, slot, (u8 *)&rec) == 0) {
        return 0;
    }
    if (rec.status == 0) {
        pad->type = rec.id >> 4;
        if (old_type != 0 && pad->type != old_type) {
            return -1;
        }
        pad->rec = rec;
        pad->rec.buttons = ~pad->rec.buttons;
    }
    return 1;
}
