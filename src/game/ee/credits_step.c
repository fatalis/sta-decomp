#include "game/ee.h"

s32 Credits_Step(void) {
    CreditsNode *n;

    if (credits_load_bss_004BC2F0.nodes != NULL && credits_load_bss_004BC2F0.file != NULL &&
            credits_load_bss_004BC2F0.file->length >= (u32)credits_load_bss_004BC2F0.step) {
        *(s64 *)&credits_load_bss_004BC2F0.pen = 0;
        n = credits_load_bss_004BC2F0.nodes;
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
        credits_load_bss_004BC2F0.time += credits_load_bss_004BC2F0.step;
        return credits_load_bss_004BC2F0.file->length < (u32)credits_load_bss_004BC2F0.time;
    }
    return -1;
}
