#include "common.h"
#include "game/core.h"

void Task_InitWrap(void) {
    Task_Init();
}

void Task_RunWrap(ResTask *task) {
    Task_Run(task);
}

void Task_FlushWrap(ResTask *task, s32 value) {
    Task_SetPriority(task, value);
}

void Task_AddWrap(ResTask *task) {
    Task_Add(task);
}

void Task_RemoveWrap(ResTask *task) {
    Task_Remove(task);
}

s32 Res_GetState(ResTask *task) {
    return Task_GetState(task);
}

ResTask *Res_StartRead(const char *name, s16 priority, void *buf) {
    return Task_Find(name, priority, buf);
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
