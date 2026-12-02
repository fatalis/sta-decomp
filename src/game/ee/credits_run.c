#include "game/ee.h"

s32 Credits_Run(void) {
    s32 n;
    s32 i;
    CreditsEntry *e;
    CreditsNode *r;
    CreditsNode *p;

    e = (CreditsEntry *)(credits_load_bss_004BC2F0.file + 1);
    n = credits_load_bss_004BC2F0.file->entry_count;
    credits_load_bss_004BC2F0.entries = e;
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
        if (credits_load_bss_004BC2F0.nodes == NULL) {
            credits_load_bss_004BC2F0.nodes = r;
        } else {
            p = credits_load_bss_004BC2F0.nodes;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = r;
        }
    }
    if (credits_load_bss_004BC2F0.nodes == NULL) {
        return -1;
    }
    return 0;
}
