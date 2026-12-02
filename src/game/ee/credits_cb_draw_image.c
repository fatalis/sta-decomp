#include "game/ee.h"

void CreditsCb_DrawImage(CreditsNode *node) {
    CreditsVertex v[4];

    if (!Credits_EvalAnim(credits_load_bss_004BC2F0.time, node->entry, v)) {
        node->hidden = 1;
    } else {
        node->hidden = 0;
    }
    node->u.image.position[0] = v[0].pos;
    node->u.image.position[1] = v[1].pos;
    node->u.image.position[2] = v[2].pos;
    node->u.image.position[3] = v[3].pos;
    node->u.image.color[0][0] = v[0].color;
    node->u.image.color[0][1] = v[0].color >> 8;
    node->u.image.color[0][2] = v[0].color >> 16;
    node->u.image.color[0][3] = v[0].color >> 24;
    node->u.image.color[1][0] = v[1].color;
    node->u.image.color[1][1] = v[1].color >> 8;
    node->u.image.color[1][2] = v[1].color >> 16;
    node->u.image.color[1][3] = v[1].color >> 24;
    node->u.image.color[2][0] = v[2].color;
    node->u.image.color[2][1] = v[2].color >> 8;
    node->u.image.color[2][2] = v[2].color >> 16;
    node->u.image.color[2][3] = v[2].color >> 24;
    node->u.image.color[3][0] = v[3].color;
    node->u.image.color[3][1] = v[3].color >> 8;
    node->u.image.color[3][2] = v[3].color >> 16;
    node->u.image.color[3][3] = v[3].color >> 24;
}
