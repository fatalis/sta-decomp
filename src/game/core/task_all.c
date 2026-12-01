#include "game/data.h"
#include "game/core.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
ResTask res_tasks[8];

void Task_InitAll(void) {
    ResIo io = { Res_Open, Res_Read, Res_Free, Res_ReleaseHandle };
    s32 i;

    for (i = 7; i >= 0; i--) {
        res_pollers[i] = NULL;
    }
    res_poller_count = 0;
    Task_SetCallback(res_pollers, 0);
    Task_Start(res_tasks, sizeof(ResTask), 8, &io);
}
