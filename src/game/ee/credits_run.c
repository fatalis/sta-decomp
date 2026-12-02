#include "game/ee.h"

s32 Credits_Run(void) {
    s32 left;
    s32 i;
    CreditsEntry *entries;
    CreditsNode *node;
    CreditsNode *last;

    entries = (CreditsEntry *)(credits_state.file + 1);
    left = credits_state.file->entry_count;
    credits_state.entries = entries;
    for (i = 0; --left != -1; i++) {
        node = Credits_AllocNode(&entries[i]);
        if (node == NULL) {
            break;
        }
        switch (entries[i].type) {
        case 2:
            Credits_InitImageNode(node);
            break;
        case 0:
        case 1:
            Credits_InitTextNode(node);
            break;
        }
        if (credits_state.nodes == NULL) {
            credits_state.nodes = node;
        } else {
            last = credits_state.nodes;
            while (last->next != NULL) {
                last = last->next;
            }
            last->next = node;
        }
    }
    if (credits_state.nodes == NULL) {
        return -1;
    }
    return 0;
}
