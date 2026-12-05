#include "game/interrupt.h"
#include "game/core.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"

/* PORTING: ticks are EE timer 0 counts (T0_MODE 0x1C1: BUSCLK/16, 9.216 MHz) plus 5000 per compare
   interrupt. The game uses them only for the frame_times profile, so a host can take them from any
   monotonic clock. */
void Timer_Update(void) {
    timer_total_ticks += *T0_COUNT + timer_intr_count * 5000;
    *T0_COUNT = 0;
    timer_intr_count = 0;
    timer_frame_flag = 0;
}

s32 Timer_GetTicks(void) {
    return *T0_COUNT + timer_intr_count * 5000;
}

s32 timer_frame_flag;
/* The timer interrupt handler counts it up. */
volatile s32 timer_intr_count;
s32 timer_total_ticks;

static void Timer_IntrHandler(void) {
    timer_intr_count++;
    *T0_MODE |= 0x400;
    ExitHandler();
}

void Timer_Init(void) {
    *T0_MODE = 0x1C1;
    *T0_COMP = 5000;
    timer_handler_ids[0] = AddIntcHandler(9, (int (*)(int))Timer_IntrHandler, -1);
    EnableIntc(9);
    timer_total_ticks += *T0_COUNT + timer_intr_count * 5000;
    *T0_COUNT = 0;
    timer_intr_count = 0;
    timer_frame_flag = 0;
}

s32 timer_handler_ids[0x2] = { -1, 0 };
