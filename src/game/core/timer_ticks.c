#include "game/core.h"
#include "sdk/eeregs.h"

void Timer_Update(void) {
    timer_total_ticks += *T0_COUNT + timer_intr_count * 5000;
    *T0_COUNT = 0;
    timer_intr_count = 0;
    timer_init_sbss_00202024 = 0;
}

s32 Timer_GetTicks(void) {
    return *T0_COUNT + timer_intr_count * 5000;
}
