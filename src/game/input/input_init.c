#include "game/input_port.h"
#include "game/ee.h"
#include "sdk/string.h"

static inline InputPort *Input_GetPort(s32 port) {
    return &input_ports[port];
}

void Input_Init(void) {
    u32 port;

    memset(input_ports, 0, sizeof(input_ports));
    Pad_Init(0);
    Pad_UpdateAll();
    for (port = 0; port < 2; port++) {
        Input_GetPort(port)->mode = 3;
        Input_GetPort(port)->settle_frames = 10;
        Pad_PortOpen(port, 0);
    }
    for (port = 0; port < 2; port++) {
        Input_GetPort(port)->repeat_mask = 0xF0;
        Input_GetPort(port)->repeat_delay = 0xF;
        Input_GetPort(port)->repeat_interval = 4;
        Pad_ClearRepeat(port, 0, 0xFFFF);
        Pad_SetRepeat(port, 0, 0xF0, 0xF, 4);
    }
}
