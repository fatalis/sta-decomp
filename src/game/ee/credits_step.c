#include "game/ee.h"

s32 Credits_Step(void) {
    CreditsNode *n;

    if (credits_state.nodes != NULL && credits_state.file != NULL &&
            credits_state.file->length >= (u32)credits_state.step) {
        *(s64 *)&credits_state.pen = 0;
        n = credits_state.nodes;
        goto check;
loop:
        n->update(n);
        if (n->hidden == 0) {
            n->draw(n);
        }
        n = n->next;
check:
        if (n != NULL) {
            goto loop;
        }
        credits_state.time += credits_state.step;
        return credits_state.file->length < (u32)credits_state.time;
    }
    return -1;
}
