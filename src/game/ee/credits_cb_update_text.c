#include "game/ee.h"

void CreditsCb_UpdateText(CreditsNode *node) {
    CreditsVertex verts[4];
    s32 i;

    if (Credits_EvalAnim(credits_state.time, node->entry, verts) == 0) {
        node->hidden = 1;
        return;
    }
    node->hidden = 0;
    if (node->entry->u.text.key_pos != 0) {
        node->u.text.pos.bytes = *(CreditsPointBytes *)&verts[0].pos;
    } else {
        node->u.text.pos.pt.x = (*node->data.text == '\n') ? verts[0].pos.x : credits_state.pen.x;
        node->u.text.pos.pt.y = credits_state.pen.y;
    }
    if (!(node->u.text.flags & 1)) {
        node->u.text.flags |= 1;
        for (i = 0; i < 8; i++) {
            node->u.text.trail[i] = node->u.text.pos.bytes;
        }
    }
    node->u.text.color[0] = verts[0].color;
    node->u.text.color[1] = verts[0].color >> 8;
    node->u.text.color[2] = verts[0].color >> 16;
    node->u.text.color[3] = verts[0].color >> 24;
}
