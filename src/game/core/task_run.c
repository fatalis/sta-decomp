#include "common.h"
#include "game/core.h"
#include "game/data.h"

void Task_InitWrap(void) {
    Task_Init();
}

void Task_RunWrap(s32 handle) {
    Task_Run((ResTask *)handle);
}

void Task_FlushWrap(s32 handle, s32 value) {
    Task_SetPriority((ResTask *)handle, value);
}

void Task_AddWrap(s32 handle) {
    Task_Add((ResTask *)handle);
}

void Task_RemoveWrap(s32 handle) {
    Task_Remove((ResTask *)handle);
}

s32 Task_KillWrap(s32 handle) {
    return Task_GetState((ResTask *)handle);
}

s32 Task_SetPriorityWrap(s8 *name, s16 priority, void *buf) {
    return (s32)Task_Find(name, priority, buf);
}

void Task_Register(void (*poller)(s32)) {
    if (poller != NULL) {
        res_pollers[res_poller_count] = poller;
        res_poller_count += 1;
        Task_SetCallback(res_pollers, res_poller_count);
    }
}

/* .bss */
void (*res_pollers[8])(s32);

s32 res_poller_count;
