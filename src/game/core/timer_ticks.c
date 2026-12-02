#include "game/core.h"
#include "sdk/eeregs.h"

void Timer_Update(void) {
    timer_init_sbss_0020201C += *T0_COUNT + timer_ticks_sbss_00202020 * 5000;
    *T0_COUNT = 0;
    timer_ticks_sbss_00202020 = 0;
    timer_init_sbss_00202024 = 0;
}

s32 Timer_GetTicks(void) {
    return *T0_COUNT + timer_ticks_sbss_00202020 * 5000;
}
