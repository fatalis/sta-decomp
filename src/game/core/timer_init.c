#include "game/interrupt.h"
#include "game/data.h"
#include "game/core.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"

volatile s32 timer_init_sbss_00202024;
volatile s32 timer_ticks_sbss_00202020;
volatile s32 timer_init_sbss_0020201C;

void Timer_IntrHandler(void) {
    timer_ticks_sbss_00202020++;
    *T0_MODE |= 0x400;
    ExitHandler();
}

void Timer_Init(void) {
    *T0_MODE = 0x1C1;
    *T0_COMP = 5000;
    timer_init_sdata_00201CC0[0] = AddIntcHandler(9, Timer_IntrHandler, -1);
    EnableIntc(9);
    timer_init_sbss_0020201C += *T0_COUNT + timer_ticks_sbss_00202020 * 5000;
    *T0_COUNT = 0;
    timer_ticks_sbss_00202020 = 0;
    timer_init_sbss_00202024 = 0;
}

s32 timer_init_sdata_00201CC0[0x2] = { -1, 0 };
