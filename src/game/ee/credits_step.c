#include "game/ee.h"

s32 Credits_Step(void) {
    CreditsNode *node;

    if (credits_state.nodes != NULL && credits_state.file != NULL &&
            credits_state.file->length >= (u32)credits_state.step) {
        *(s64 *)&credits_state.pen = 0;
        node = credits_state.nodes;
        goto check;
loop:
        node->update(node);
        if (node->hidden == 0) {
            node->draw(node);
        }
        node = node->next;
check:
        if (node != NULL) {
            goto loop;
        }
        credits_state.time += credits_state.step;
        return credits_state.file->length < (u32)credits_state.time;
    }
    return -1;
}
