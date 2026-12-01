#include "common.h"
#include "game/player.h"
#include "game/input_port.h"
#include "game/input.h"

s32 Pad_AnyButtonPressed(void) {
    Input_Poll();
    return (menu_bss_00317230[0].pressed & 0xF008) != 0;
}
