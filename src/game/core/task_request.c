#include "game/core.h"

ResTask *Task_Request(const char *name, s16 priority, u8 *buf) {
    s32 i;
    ResTask *task;
    s32 accepted;

    task = NULL;
    for (i = 0; i < res_queue.count; i++) {
        task = (ResTask *)((u32)res_queue.tasks + (u32)res_queue.stride * i);
        if (task->state == 0) {
            task->buf = buf;
            if (res_io.open != NULL) {
                accepted = res_io.open(task, name);
            } else {
                accepted = 0;
            }
            if (accepted == 0) {
                task = NULL;
            } else {
                task->state = 2;
                task->request = 2;
                task->priority = priority;
                task->continuous = 0;
                task->buf = buf;
                task->buf_start = buf;
                task->owner = res_queue.poller_current;
            }
            break;
        }
        task = NULL;
    }
    return task;
}
