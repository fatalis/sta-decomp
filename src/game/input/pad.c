#include "common.h"
#include "game/player.h"

s32 Pad_AnyButtonPressed(void) {
    Input_Poll();
    return ((*gMapCommandBss_00317238) & 0xF008) != 0;
}
