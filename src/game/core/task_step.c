#include "game/core.h"
#include "game/data.h"

static s32 Task_Step(ResTask *p);

static inline void clr_Task_RunAll(ResTask *p) {
    s32 (*f)(ResTask *);

    p->state = 0;
    p->request = 0;
    p->owner = -1;
    f = res_io.close;
    if (f != NULL) {
        f(p);
    }
}

static inline void mk(ResTask *a) {
    u32 i;
    ResTask *p;

    if (a == NULL) {
        for (i = 0; i < res_queue.count; i++) {
            p = (ResTask *)(res_queue.tasks + res_queue.stride * i);
            if (p->request == 2) {
                p->request = 3;
            }
        }
    } else if (a->request == 2) {
        a->request = 3;
    }
}

s32 Task_RunAll(ResTask *a) {
    u32 i;
    s32 st;

    if (a == NULL) {
        if (res_queue_started != 0) {
            st = res_queue.state;
            if (st == 1 || st == 4) {
                mk(NULL);
                if (Task_Step(NULL) != 0) {
                    return 1;
                }
            }
        }
        res_queue.state = 0;
        for (i = 0; i < res_queue.count; i++) {
            clr_Task_RunAll((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        if (a->state == 1 || a->state == 4) {
            mk(a);
            if (Task_Step(a) != 0) {
                return 1;
            }
        }
        clr_Task_RunAll(a);
    }
    return 0;
}

static inline void clr_Task_Run(ResTask *p) {
    s32 (*f)(ResTask *);

    p->state = 0;
    p->request = 0;
    p->owner = -1;
    f = res_io.close;
    if (f != NULL) {
        f(p);
    }
}

s32 Task_Run(ResTask *a) {
    u32 i;
    s32 st;

    if (a == NULL) {
        st = res_queue.state;
        if ((st == 1 || st == 4) && Task_Step(NULL) != 0) {
            return 1;
        }
        res_queue.state = 0;
        for (i = 0; i < res_queue.count; i++) {
            clr_Task_Run((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        if ((a->state == 1 || a->state == 4) && Task_Step(a) != 0) {
            return 1;
        }
        clr_Task_Run(a);
    }
    return 0;
}

static s32 Task_Step(ResTask *p) {
    s32 s;

    if (!res_queue.no_schedule) {
        if (p == NULL) {
            while ((s = res_queue.state) == 1 || s == 4) {
                if (res_queue.poller_current != -1) {
                    res_queue.current_only = 1;
                }
                Task_Init();
            }
            res_queue.current_only = 0;
        } else {
            while ((s = p->state) == 1 || s == 4) {
                if (res_queue.poller_current != -1) {
                    res_queue.current_only = 1;
                }
                Task_Init();
            }
            res_queue.current_only = 0;
        }
        return 0;
    }
    return 0;
}

void Task_SetPriority(ResTask *task, s32 value) {
    if (task != NULL) {
        task->unk_0E = value;
    }
}

void Task_Add(ResTask *a) {
    u32 i;

    if (a == 0) {
        for (i = 0; i < res_queue.count; i++) {
            ((ResTask *)(res_queue.tasks + res_queue.stride * i))->request = 1;
        }
    } else {
        a->request = 1;
    }
}

static inline void f(ResTask *p) {
    if (p->state == 2 || p->state == 5) {
        p->request = 2;
        p->state = 2;
    }
}

void Task_Remove(ResTask *a) {
    u32 i;

    if (a == NULL) {
        for (i = 0; i < res_queue.count; i++) {
            f((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        f(a);
    }
}

s32 Task_GetState(ResTask *p) {
    if (p == NULL) {
        return (u8)res_queue.state;
    }
    return (s8)p->state;
}
