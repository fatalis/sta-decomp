#include "game/core.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
ResTask res_tasks[8];

void Res_Init(void) {
    ResIo io = { Res_Open, Res_Read, Res_Close, Res_WaitRead };
    s32 i;

    for (i = 7; i >= 0; i--) {
        res_pollers[i] = NULL;
    }
    res_poller_count = 0;
    Task_SetPollers(res_pollers, 0);
    Task_Init(res_tasks, sizeof(ResTask), 8, &io);
}
