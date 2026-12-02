#include "game/ee.h"

s32 Credits_Run(void) {
    s32 n;
    s32 i;
    CreditsEntry *e;
    CreditsNode *r;
    CreditsNode *p;

    e = (CreditsEntry *)(credits_state.file + 1);
    n = credits_state.file->entry_count;
    credits_state.entries = e;
    for (i = 0; --n != -1; i++) {
        r = Credits_AllocNode(&e[i]);
        if (r == NULL) {
            break;
        }
        switch (e[i].type) {
        case 2:
            Credits_ParseHeader(r);
            break;
        case 0:
        case 1:
            Credits_BindCallbacks(r);
            break;
        }
        if (credits_state.nodes == NULL) {
            credits_state.nodes = r;
        } else {
            p = credits_state.nodes;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = r;
        }
    }
    if (credits_state.nodes == NULL) {
        return -1;
    }
    return 0;
}
