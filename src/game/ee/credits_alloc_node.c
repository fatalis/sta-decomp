#include "game/ee.h"
#include "sdk/string.h"

CreditsNode *Credits_AllocNode(CreditsEntry *entry) {
    CreditsNode *node = Credits_Alloc(sizeof(CreditsNode), 1);

    if (!node) {
        return NULL;
    }
    memset(node, 0, sizeof(CreditsNode));
    node->entry = entry;
    return node;
}
