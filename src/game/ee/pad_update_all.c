#include "game/input_port.h"
#include "sdk/libpad.h"

void Pad_UpdateAll(void) {
    u8 act[6];
    s32 port;
    s32 slot;
    PadPort *pad;
    s32 id;
    s32 ext_id;
    s32 result;
    s32 i;
    u16 old_buttons;

    for (port = 0; port < 2; port++) {
        for (slot = 0; slot < 4; slot++) {
            if (!((pad_state.open[port] >> slot) & 1)) {
                continue;
            }
            pad = &pad_state.ports[port * 4 + slot];
            if ((pad->state = scePadGetState(port, slot)) == 0) {
                pad->phase = 0;
            }
            pad->req_state = scePadGetReqState(port, slot);
            switch (pad->phase) {
            case 0:
                pad->mode = -1;
                if (pad->state == 0) {
                    break;
                }
                id = scePadInfoMode(port, slot, 1, 0);
                if (id == 0) {
                    break;
                }
                ext_id = scePadInfoMode(port, slot, 2, 0);
                pad->flags = 0;
                if (ext_id > 0) {
                    id = ext_id;
                }
                pad->act_aligned = 0;
                /* IDs 2, 3 and 0x100 leave the phase unchanged. */
                if (id < 7) {
                    if (id >= 5) {
                        continue;
                    }
                    if (id < 2) {
                        continue;
                    }
                    if (id >= 4) {
                        pad->phase = 0x28;
                    }
                } else {
                    if (id == 0x100) {
                        continue;
                    }
                    if (id > 0x100) {
                        continue;
                    }
                    if (id != 7) {
                        continue;
                    }
                    pad->phase = 0x46;
                }
                break;
            case 0x28:
            case 0x46:
                if (pad->phase != 0x28 || scePadInfoMode(port, slot, 4, -1) != 0) {
                    pad->flags |= 1;
                }
                if ((pad->act_count = scePadInfoAct(port, slot, -1, 0)) != 0) {
                    pad->flags |= 2;
                }
                if (scePadInfoPressMode(port, slot) == 1) {
                    pad->flags |= 4;
                }
                if ((pad->flags & 1) && (pad->req_mode == 1 || pad->req_mode == 2)) {
                    pad->phase = 0x6E;
                } else if (pad->req_mode == 0) {
                    pad->phase = 0x64;
                } else if (pad->phase == 0x28) {
                    pad->phase = 0xFD;
                } else {
                    pad->phase = 0xFE;
                }
                break;
            case 0x64:
                if (scePadSetMainMode(port, slot, 0, pad->lock) == 1) {
                    pad->phase = 0x65;
                }
                break;
            case 0x65:
                if (pad->req_state == 1) {
                    pad->phase = 0x64;
                }
                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->act_aligned = 0;
                    pad->phase = 0xFD;
                }
                break;
            case 0x6E:
                if (scePadSetMainMode(port, slot, 1, pad->lock) == 1) {
                    pad->phase = 0x6F;
                }
                break;
            case 0x6F:
                if (pad->req_state == 1) {
                    pad->phase = 0x6E;
                }
                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->act_aligned = 0;
                    if (scePadInfoPressMode(port, slot) == 1) {
                        pad->flags |= 4;
                    }
                    pad->phase = 0xFE;
                }
                break;
            case 0x78:
                if (scePadEnterPressMode(port, slot) == 1) {
                    pad->phase = 0x79;
                }
                break;
            case 0x79:
                if (pad->req_state == 1) {
                    pad->phase = 0x78;
                }
                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->phase = 0xFF;
                }
                break;
            case 0x82:
                if (scePadExitPressMode(port, slot) == 1) {
                    pad->phase = 0x83;
                }
                break;
            case 0x83:
                if (pad->req_state == 1) {
                    pad->phase = 0x82;
                }
                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->phase = 0xFE;
                }
                break;
            case 0xC8:
                for (i = 0; i < 6; i++) {
                    act[i] = 0xFF;
                    pad->act[i] = 0;
                }
                for (i = 0; i < pad->act_count; i++) {
                    act[i] = i;
                }
                if (scePadSetActAlign(port, slot, act) == 1) {
                    pad->phase++;
                }
                break;
            case 0xC9:
                if (pad->req_state == 1) {
                    pad->phase--;
                }
                if (pad->req_state == 0) {
                    pad->act_aligned = 1;
                    pad->phase = pad->saved_phase;
                }
                break;
            case 0xFF:
                if (pad->req_mode == 2) {
                    pad->req_mode = 0xFF;
                }
                if (pad->req_mode < 2) {
                    pad->phase = 0x82;
                    pad->mode = -1;
                    break;
                }
                pad->mode = 2;
                if (pad->act_aligned || !(pad->flags & 2)) {
                    goto read_pad;
                }
                pad->saved_phase = pad->phase;
                pad->phase = 0xC8;
                break;
            case 0xFE:
                if (pad->req_mode == 1) {
                    pad->req_mode = 0xFF;
                }
                if (pad->req_mode == 0) {
                    pad->mode = -1;
                    pad->phase = 0;
                    break;
                }
                if (pad->req_mode == 2) {
                    if (pad->flags & 4) {
                        pad->phase = 0x78;
                        pad->mode = -1;
                        break;
                    }
                }
                pad->mode = 1;
                if (pad->act_aligned == 0 && (pad->flags & 2)) {
                    pad->saved_phase = pad->phase;
                    pad->phase = 0xC8;
                } else {
                    goto read_pad;
                }
                break;
            case 0xFD: {
                /* The signed byte/word copy keeps the request in v1 while
                 * ee-gcc schedules the subtraction in the branch delay slot. */
                s8 requested_mode = pad->req_mode;
                s32 mode = requested_mode;

                if (pad->req_mode == 0) {
                    pad->req_mode = 0xFF;
                } else {
                    requested_mode = mode;
                }
                if ((u8)(pad->req_mode - 1) < 2) {
                    pad->mode = -1;
                    pad->phase = 0;
                    break;
                }
                pad->mode = 0;
                if (pad->act_aligned == 0 && (pad->flags & 2)) {
                    pad->saved_phase = pad->phase;
                    pad->phase = 0xC8;
                    break;
                }
                goto read_pad;
            }
read_pad:
                old_buttons = pad->rec.buttons;
                result = Pad_Read(pad, port, slot);
                if (result != 0) {
                    if (result == -1) {
                        pad->phase = 0;
                    }
                    pad->rec.pressed = pad->rec.buttons & ~old_buttons;
                    Pad_StepRepeat(pad);
                    if ((pad->flags & 2) && pad->state == 6) {
                        scePadSetActDirect(port, slot, pad->act);
                    }
                }
                break;
            }
        }
    }
}
