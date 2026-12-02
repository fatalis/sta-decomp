#include "game/ee.h"

void Credits_InitImageNode(CreditsNode *node) {
    CreditsEntry *entry = node->entry;
    u8 *rect_keys;
    u8 *tim;
    f32 coord;

    rect_keys = (u8 *)entry + (s32)entry->keys[0];
    tim = (u8 *)entry + entry->data_offset;
    node->update = CreditsCb_UpdateImage;
    node->draw = CreditsCb_DrawImage;
    node->hidden = 1;
    node->rect_keys = rect_keys;
    node->data.tim = tim;
    coord = (f32)entry->u.image_uv.x / 1000.0f;
    node->u.image.uv[2].x = coord;
    node->u.image.uv[0].x = coord;
    coord = (f32)(entry->u.image_uv.x + entry->u.image_uv.width) / 1000.0f;
    node->u.image.uv[3].x = coord;
    node->u.image.uv[1].x = coord;
    coord = (f32)entry->u.image_uv.y / 1000.0f;
    node->u.image.uv[1].y = coord;
    node->u.image.uv[0].y = coord;
    coord = (f32)(entry->u.image_uv.y + entry->u.image_uv.height) / 1000.0f;
    node->u.image.uv[3].y = coord;
    node->u.image.uv[2].y = coord;
}
