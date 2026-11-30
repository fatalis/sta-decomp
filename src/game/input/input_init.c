#include "game/input_port.h"
#include "game/ee.h"
#include "sdk/string.h"


static inline InputPort *getPort(s32 port) {
    return &gMenuBss_00317230[port];
}

void Input_Init_2_0015FC60(void) {
    u32 port;

    memset(gMenuBss_00317230, 0, sizeof(gMenuBss_00317230));
    Pad_Init_3_001D7290(0);
    Pad_UpdateAll_3_001D7350();
    for (port = 0; port < 2; port++) {
        getPort(port)->mode = 3;
        getPort(port)->settleFrames = 10;
        Pad_PortOpen_3_001D72F8(port, 0);
    }
    for (port = 0; port < 2; port++) {
        getPort(port)->repeatMask = 0xF0;
        getPort(port)->repeatDelay = 0xF;
        getPort(port)->repeatInterval = 4;
        Pad_ClearRepeat_3_001D7C80(port, 0, 0xFFFF);
        Pad_SetRepeat_3_001D7C08(port, 0, 0xF0, 0xF, 4);
    }
}
