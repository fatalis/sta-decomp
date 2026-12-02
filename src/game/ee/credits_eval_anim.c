#include "game/ee.h"

s32 Credits_EvalAnim(u32 time, CreditsEntry *entry, CreditsVertex *v) {
    s32 i;
    s32 n;
    CreditsKey *key;
    s32 key_off;

    if (time < entry->start) {
        return 0;
    }
    time -= entry->start;
    for (i = 0; i < 2; i++) {
        key_off = (s32)entry->keys[i];
        if (key_off == 0) {
            continue;
        }
        key = (CreditsKey *)((u8 *)entry + key_off);
        key++;
        n = entry->key_count[i] - 1;
        while (n != 0 && time >= key->time) {
            n--;
            key++;
        }
        key--;
        if (n == 0) {
            return 0;
        }
        if (key->unk_8 == 1) {
            return 0;
        }
        if (i == 0) {
            Credits_EvalRect(time, key, v, entry->align);
        } else {
            Credits_EvalColor(time, key, v);
        }
    }
    return 1;
}
