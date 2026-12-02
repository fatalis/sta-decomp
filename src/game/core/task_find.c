#include "game/core.h"

ResTask *Task_Find(const char *name, s16 priority, u8 *buf) {
    s32 i;
    ResTask *record;
    s32 accepted;

    record = NULL;
    for (i = 0; i < res_queue.count; i++) {
        record = (ResTask *)((u32)res_queue.tasks + (u32)res_queue.stride * i);
        if (record->state == 0) {
            record->buf = buf;
            if (res_io.open != NULL) {
                accepted = res_io.open(record, name);
            } else {
                accepted = 0;
            }
            if (accepted == 0) {
                record = NULL;
            } else {
                record->state = 2;
                record->request = 2;
                record->priority = priority;
                record->unk_0E = 0;
                record->buf = buf;
                record->buf_start = buf;
                record->owner = res_queue.poller_current;
            }
            break;
        }
        record = NULL;
    }
    return record;
}
