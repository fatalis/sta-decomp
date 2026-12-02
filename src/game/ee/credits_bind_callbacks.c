#include "game/ee.h"

void Credits_BindCallbacks(CreditsNode *node) {
    CreditsEntry *entry = node->entry;
    u8 *rect_keys;
    u16 **text_field = &node->data.text;
    u16 *text = (u16 *)((u8 *)entry + entry->data_offset);

    node->update = CreditsCb_DrawSprites;
    *text_field = text;
    node->draw = CreditsCb_DrawText;
    rect_keys = (u8 *)entry + (s32)entry->keys[0];
    node->hidden = 1;
    node->rect_keys = rect_keys;
    node->color_keys = (u8 *)entry + (s32)entry->keys[1];
}
