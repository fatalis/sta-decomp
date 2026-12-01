#include "game/gfx_types.h"
#include "game/core.h"
#include "game/data.h"

static void Task_Schedule(void);
static s32 Task_Dispatch(ResTask *p);

/* round 2 near-miss: 8 words: li constants scheduled between the two lw of the loop-2 preheader */
static inline u8 *get_Task_Init(u32 i) {
    ResQueue *l = &res_queue;

    return l->tasks + l->stride * i;
}

void Task_Init(void) {
    u32 i;
    s32 j;
    u32 n;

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
    n = res_queue.count;
    for (j = 0; j < n; j++) {
        u8 c = *get_Task_Init(j);

        if (c == 1) {
            res_queue.state = 1;
            break;
        }
        if (c == 3) {
            res_queue.state = 3;
        }
        if (c == 6) {
            res_queue.state = 6;
        }
        if (c == 2 && res_queue.state != 3 && res_queue.state != 6) {
            res_queue.state = 2;
        }
    }
    if (!res_queue.no_schedule) {
        Task_Schedule();
    }
}

void Task_SetCallback(void (**pollers)(s32), s32 count) {
    if (pollers != NULL) {
        res_queue.pollers = pollers;
        res_queue.poller_count = count;
        res_queue.poller_current = -1;
    }
}

void Task_Start(ResTask *tasks, s32 stride, u32 count, ResIo *io) {
    if (res_queue_started == 0 && tasks != NULL && io != NULL) {
        res_io = *io;
        res_queue.count = count;
        res_queue.stride = stride;
        res_queue.tasks = (u8 *)tasks;
        res_queue.no_schedule = 0;
        res_queue.unk_1C_1 = 0;
        res_queue.current_only = 0;
        Task_RunAll(NULL);
        res_queue_started = 1;
    }
}

static inline s32 cb(ResTask *e) {
    s32 (*f)(ResTask *) = res_io.wait;

    return f ? f(e) : 0;
}

static inline void get3(ResTask **pe, u32 i) {
    *pe = (ResTask *)(res_queue.tasks + res_queue.stride * i);
}

static inline ResTask *get_Task_SetCallback(u32 i) {
    return (ResTask *)(res_queue.tasks + res_queue.stride * i);
}

static void Task_Schedule(void) {
    u32 i;
    ResTask *p;
    u32 k;
    ResTask *q;
    ResTask *e;
    s32 j;
    s32 foundv;
    s32 minv;
    u32 found;
    u32 mi;

    minv = foundv = 0x10000;
    mi = found = -1;
    {
        for (j = 0; j < res_queue.count; j++) {
            get3(&e, j);
            if (e->state == 1 || e->state == 4) {
                if (found != -1) {
                    return;
                }
                foundv = e->priority;
                found = j;
            } else if (e->request == 2 && e->priority < minv) {
                minv = e->priority;
                mi = j;
            }
        }
    }
    if (mi != -1 && minv < foundv) {
        if (found == -1) {
            e = get_Task_SetCallback(mi);
            e->state = 1;
            Task_Dispatch(e);
        } else {
            e = get_Task_SetCallback(found);
            if (e->request == 2) {
                e->request = 3;
            }
        }
    } else if (found != -1) {
        e = get_Task_SetCallback(found);
        if (cb(e) == 0 && e->request == 2) {
            Task_Dispatch(e);
        }
    }
    for (i = 0; i < res_queue.count; i++) {
        q = get_Task_SetCallback(i);
        if (q->request == 1) {
            if (q->state == 1 || q->state == 4) {
                if (cb(q) == 0) {
                    q->state = 0;
                    q->request = 0;
                    q->owner = -1;
                    if (res_io.close) {
                        res_io.close(q);
                    }
                }
            } else {
                q->state = 0;
                q->request = 0;
                q->owner = -1;
                if (res_io.close) {
                    res_io.close(q);
                }
            }
        }
    }
    for (k = 0; k < res_queue.count; k++) {
        p = get_Task_SetCallback(k);
        if (p->request == 3) {
            if (p->state == 1) {
                if (cb(p) == 0) {
                    p->state = 2;
                    p->request = 0;
                }
            } else if (p->state == 4) {
                if (cb(p) == 0) {
                    p->state = 5;
                }
            } else {
                p->request = 0;
            }
        }
    }
    for (k = 0; k < res_queue.count; k++) {
        p = get_Task_SetCallback(k);
        if (p->request == 4) {
            if (p->state == 6) {
                if (res_io.close) {
                    res_io.close(p);
                }
                p->state = 3;
                p->request = 0;
                p->remaining = 0;
            } else {
                p->request = 0;
            }
        }
    }
}

static s32 Task_Dispatch(ResTask *p) {
    if (p == NULL) {
        return -1;
    }
    if (p->buf == NULL) {
        return -1;
    }
    if (p->state != 1) {
        return -1;
    }
    if (p->request != 2) {
        return -1;
    }
    if (res_io.read != NULL) {
        if (res_io.read(p, 0x20000) != 0) {
            if (p->unk_0E != 0) {
                p->buf += 0x20000;
                p->remaining -= 0x20000;
            } else {
                p->buf = p->buf_start;
                p->remaining -= 0x20000;
                p->state = 4;
                p->request = 3;
            }
            return 0;
        }
        if (res_io.close != NULL) {
            if (res_io.close(p) != 0) {
                p->state = 3;
            } else {
                p->state = 6;
            }
        } else {
            p->state = 6;
        }
        p->request = 0;
        p->remaining = 0;
        return 1;
    }
    return -1;
}

/* .bss */
ResQueue res_queue;
ResIo res_io;
s32 res_queue_started;
