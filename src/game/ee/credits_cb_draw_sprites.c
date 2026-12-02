#include "game/ee.h"

void CreditsCb_DrawSprites(CreditsNode *node) {
    CreditsVertex v[4];
    s32 i;

    if (Credits_EvalAnim(credits_load_bss_004BC2F0.time, node->entry, v) == 0) {
        node->hidden = 1;
        return;
    }
    node->hidden = 0;
    if (node->entry->u.text.key_pos != 0) {
        node->u.text.pos.bytes = *(CreditsPointBytes *)&v[0].pos;
    } else {
        node->u.text.pos.pt.x =
                (*node->data.text == '\n') ? v[0].pos.x : credits_load_bss_004BC2F0.pen.x;
        node->u.text.pos.pt.y = credits_load_bss_004BC2F0.pen.y;
    }
    if (!(node->u.text.flags & 1)) {
        node->u.text.flags |= 1;
        for (i = 0; i < 8; i++) {
            node->u.text.trail[i] = node->u.text.pos.bytes;
        }
    }
    node->u.text.color[0] = v[0].color;
    node->u.text.color[1] = v[0].color >> 8;
    node->u.text.color[2] = v[0].color >> 16;
    node->u.text.color[3] = v[0].color >> 24;
}
