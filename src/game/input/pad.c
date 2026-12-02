#include "common.h"
#include "game/player.h"
#include "game/input_port.h"
#include "game/input.h"

s32 Pad_AnyButtonPressed(void) {
    Input_Poll();
    return (input_ports[0].pressed & 0xF008) != 0;
}
