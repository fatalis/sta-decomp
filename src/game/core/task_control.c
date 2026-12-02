#include "game/core.h"

static s32 Task_Wait(ResTask *task);

static inline void Task_FreeInline(ResTask *task) {
    s32 (*close_fn)(ResTask *);

    task->state = 0;
    task->request = 0;
    task->owner = -1;
    close_fn = res_io.close;
    if (close_fn != NULL) {
        close_fn(task);
    }
}

static inline void Task_StopReadsInline(ResTask *task) {
    u32 i;
    ResTask *cur;

    if (task == NULL) {
        for (i = 0; i < res_queue.count; i++) {
            cur = (ResTask *)(res_queue.tasks + res_queue.stride * i);
            if (cur->request == 2) {
                cur->request = 3;
            }
        }
    } else if (task->request == 2) {
        task->request = 3;
    }
}

s32 Task_Cancel(ResTask *task) {
    u32 i;
    s32 state;

    if (task == NULL) {
        if (res_queue_started != 0) {
            state = res_queue.state;
            if (state == 1 || state == 4) {
                Task_StopReadsInline(NULL);
                if (Task_Wait(NULL) != 0) {
                    return 1;
                }
            }
        }
        res_queue.state = 0;
        for (i = 0; i < res_queue.count; i++) {
            Task_FreeInline((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        if (task->state == 1 || task->state == 4) {
            Task_StopReadsInline(task);
            if (Task_Wait(task) != 0) {
                return 1;
            }
        }
        Task_FreeInline(task);
    }
    return 0;
}

s32 Task_Free(ResTask *task) {
    u32 i;
    s32 state;

    if (task == NULL) {
        state = res_queue.state;
        if ((state == 1 || state == 4) && Task_Wait(NULL) != 0) {
            return 1;
        }
        res_queue.state = 0;
        for (i = 0; i < res_queue.count; i++) {
            Task_FreeInline((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        if ((task->state == 1 || task->state == 4) && Task_Wait(task) != 0) {
            return 1;
        }
        Task_FreeInline(task);
    }
    return 0;
}

static s32 Task_Wait(ResTask *task) {
    s32 state;

    if (!res_queue.no_schedule) {
        if (task == NULL) {
            while ((state = res_queue.state) == 1 || state == 4) {
                if (res_queue.poller_current != -1) {
                    res_queue.current_only = 1;
                }
                Task_Update();
            }
            res_queue.current_only = 0;
        } else {
            while ((state = task->state) == 1 || state == 4) {
                if (res_queue.poller_current != -1) {
                    res_queue.current_only = 1;
                }
                Task_Update();
            }
            res_queue.current_only = 0;
        }
        return 0;
    }
    return 0;
}

void Task_SetContinuous(ResTask *task, s32 value) {
    if (task != NULL) {
        task->continuous = value;
    }
}

void Task_Release(ResTask *task) {
    u32 i;

    if (task == 0) {
        for (i = 0; i < res_queue.count; i++) {
            ((ResTask *)(res_queue.tasks + res_queue.stride * i))->request = 1;
        }
    } else {
        task->request = 1;
    }
}

static inline void Task_ResumeInline(ResTask *task) {
    if (task->state == 2 || task->state == 5) {
        task->request = 2;
        task->state = 2;
    }
}

void Task_Resume(ResTask *task) {
    u32 i;

    if (task == NULL) {
        for (i = 0; i < res_queue.count; i++) {
            Task_ResumeInline((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        Task_ResumeInline(task);
    }
}

s32 Task_GetState(ResTask *task) {
    if (task == NULL) {
        return (u8)res_queue.state;
    }
    return (s8)task->state;
}
