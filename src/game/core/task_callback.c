#include "game/gfx_types.h"
#include "game/core.h"

static void Task_Schedule(void);
static s32 Task_ReadChunk(ResTask *task);

static inline u8 *Task_SlotInline(u32 i) {
    ResQueue *queue = &res_queue;

    return queue->tasks + queue->stride * i;
}

void Task_Update(void) {
    u32 i;
    s32 j;
    u32 count;

    if (!res_queue.current_only) {
        for (i = 0; i < res_queue.poller_count; i++) {
            res_queue.poller_current = i;
            res_queue.pollers[i](0);
        }
        res_queue.poller_current = -1;
    } else if (res_queue.poller_current != -1) {
        res_queue.pollers[res_queue.poller_current](0);
    }
    res_queue.state = 0;
    count = res_queue.count;
    for (j = 0; j < count; j++) {
        u8 state = *Task_SlotInline(j);

        if (state == 1) {
            res_queue.state = 1;
            break;
        }
        if (state == 3) {
            res_queue.state = 3;
        }
        if (state == 6) {
            res_queue.state = 6;
        }
        if (state == 2 && res_queue.state != 3 && res_queue.state != 6) {
            res_queue.state = 2;
        }
    }
    if (!res_queue.no_schedule) {
        Task_Schedule();
    }
}

void Task_SetPollers(void (**pollers)(s32), s32 count) {
    if (pollers != NULL) {
        res_queue.pollers = pollers;
        res_queue.poller_count = count;
        res_queue.poller_current = -1;
    }
}

void Task_Init(ResTask *tasks, s32 stride, u32 count, ResIo *io) {
    if (res_queue_started == 0 && tasks != NULL && io != NULL) {
        res_io = *io;
        res_queue.count = count;
        res_queue.stride = stride;
        res_queue.tasks = (u8 *)tasks;
        res_queue.no_schedule = 0;
        res_queue.unk_1C_1 = 0;
        res_queue.current_only = 0;
        Task_Cancel(NULL);
        res_queue_started = 1;
    }
}

static inline s32 Task_WaitIoInline(ResTask *task) {
    s32 (*wait)(ResTask *) = res_io.wait;

    return wait ? wait(task) : 0;
}

static inline void Task_GetToInline(ResTask **out, u32 i) {
    *out = (ResTask *)(res_queue.tasks + res_queue.stride * i);
}

static inline ResTask *Task_GetInline(u32 i) {
    return (ResTask *)(res_queue.tasks + res_queue.stride * i);
}

static void Task_Schedule(void) {
    u32 i;
    ResTask *pending;
    u32 k;
    ResTask *released;
    ResTask *task;
    s32 j;
    s32 active_priority;
    s32 min_priority;
    u32 active;
    u32 min_index;

    min_priority = active_priority = 0x10000;
    min_index = active = -1;
    {
        for (j = 0; j < res_queue.count; j++) {
            Task_GetToInline(&task, j);
            if (task->state == 1 || task->state == 4) {
                if (active != -1) {
                    return;
                }
                active_priority = task->priority;
                active = j;
            } else if (task->request == 2 && task->priority < min_priority) {
                min_priority = task->priority;
                min_index = j;
            }
        }
    }
    if (min_index != -1 && min_priority < active_priority) {
        if (active == -1) {
            task = Task_GetInline(min_index);
            task->state = 1;
            Task_ReadChunk(task);
        } else {
            task = Task_GetInline(active);
            if (task->request == 2) {
                task->request = 3;
            }
        }
    } else if (active != -1) {
        task = Task_GetInline(active);
        if (Task_WaitIoInline(task) == 0 && task->request == 2) {
            Task_ReadChunk(task);
        }
    }
    for (i = 0; i < res_queue.count; i++) {
        released = Task_GetInline(i);
        if (released->request == 1) {
            if (released->state == 1 || released->state == 4) {
                if (Task_WaitIoInline(released) == 0) {
                    released->state = 0;
                    released->request = 0;
                    released->owner = -1;
                    if (res_io.close) {
                        res_io.close(released);
                    }
                }
            } else {
                released->state = 0;
                released->request = 0;
                released->owner = -1;
                if (res_io.close) {
                    res_io.close(released);
                }
            }
        }
    }
    for (k = 0; k < res_queue.count; k++) {
        pending = Task_GetInline(k);
        if (pending->request == 3) {
            if (pending->state == 1) {
                if (Task_WaitIoInline(pending) == 0) {
                    pending->state = 2;
                    pending->request = 0;
                }
            } else if (pending->state == 4) {
                if (Task_WaitIoInline(pending) == 0) {
                    pending->state = 5;
                }
            } else {
                pending->request = 0;
            }
        }
    }
    for (k = 0; k < res_queue.count; k++) {
        pending = Task_GetInline(k);
        if (pending->request == 4) {
            if (pending->state == 6) {
                if (res_io.close) {
                    res_io.close(pending);
                }
                pending->state = 3;
                pending->request = 0;
                pending->remaining = 0;
            } else {
                pending->request = 0;
            }
        }
    }
}

static s32 Task_ReadChunk(ResTask *task) {
    if (task == NULL) {
        return -1;
    }
    if (task->buf == NULL) {
        return -1;
    }
    if (task->state != 1) {
        return -1;
    }
    if (task->request != 2) {
        return -1;
    }
    if (res_io.read != NULL) {
        if (res_io.read(task, 0x20000) != 0) {
            if (task->continuous != 0) {
                task->buf += 0x20000;
                task->remaining -= 0x20000;
            } else {
                task->buf = task->buf_start;
                task->remaining -= 0x20000;
                task->state = 4;
                task->request = 3;
            }
            return 0;
        }
        if (res_io.close != NULL) {
            if (res_io.close(task) != 0) {
                task->state = 3;
            } else {
                task->state = 6;
            }
        } else {
            task->state = 6;
        }
        task->request = 0;
        task->remaining = 0;
        return 1;
    }
    return -1;
}

ResQueue res_queue;
ResIo res_io;
s32 res_queue_started;
