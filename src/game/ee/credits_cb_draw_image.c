#include "game/ee.h"

void CreditsCb_UpdateImage(CreditsNode *node) {
    CreditsVertex verts[4];

    if (!Credits_EvalAnim(credits_state.time, node->entry, verts)) {
        node->hidden = 1;
    } else {
        node->hidden = 0;
    }
    node->u.image.position[0] = verts[0].pos;
    node->u.image.position[1] = verts[1].pos;
    node->u.image.position[2] = verts[2].pos;
    node->u.image.position[3] = verts[3].pos;
    node->u.image.color[0][0] = verts[0].color;
    node->u.image.color[0][1] = verts[0].color >> 8;
    node->u.image.color[0][2] = verts[0].color >> 16;
    node->u.image.color[0][3] = verts[0].color >> 24;
    node->u.image.color[1][0] = verts[1].color;
    node->u.image.color[1][1] = verts[1].color >> 8;
    node->u.image.color[1][2] = verts[1].color >> 16;
    node->u.image.color[1][3] = verts[1].color >> 24;
    node->u.image.color[2][0] = verts[2].color;
    node->u.image.color[2][1] = verts[2].color >> 8;
    node->u.image.color[2][2] = verts[2].color >> 16;
    node->u.image.color[2][3] = verts[2].color >> 24;
    node->u.image.color[3][0] = verts[3].color;
    node->u.image.color[3][1] = verts[3].color >> 8;
    node->u.image.color[3][2] = verts[3].color >> 16;
    node->u.image.color[3][3] = verts[3].color >> 24;
}
