#include "common.h"
#include "game/core.h"

void Res_Update(void) {
    Task_Update();
}

void Res_Free(ResTask *task) {
    Task_Free(task);
}

void Res_SetContinuous(ResTask *task, s32 value) {
    Task_SetContinuous(task, value);
}

void Res_Release(ResTask *task) {
    Task_Release(task);
}

void Res_Resume(ResTask *task) {
    Task_Resume(task);
}

s32 Res_GetState(ResTask *task) {
    return Task_GetState(task);
}

ResTask *Res_StartRead(const char *name, s16 priority, void *buf) {
    return Task_Request(name, priority, buf);
}

void Task_Register(void (*poller)(s32)) {
    if (poller != NULL) {
        res_pollers[res_poller_count] = poller;
        res_poller_count += 1;
        Task_SetPollers(res_pollers, res_poller_count);
    }
}

void (*res_pollers[8])(s32);

s32 res_poller_count;
