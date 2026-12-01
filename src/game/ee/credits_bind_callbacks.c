#include "game/ee.h"

void Credits_BindCallbacks(CreditsNode *node) {
    CreditsEntry *entry = node->entry;
    u8 *rectKeys;
    u16 **textField = &node->text;
    u16 *text = (u16 *)((u8 *)entry + entry->textOffset);

    node->update = CreditsCb_DrawSprites;
    *textField = text;
    node->draw = CreditsCb_DrawText;
    rectKeys = (u8 *)entry + entry->rectOffset;
    node->skipDraw = 1;
    node->rectKeys = rectKeys;
    node->colorKeys = (u8 *)entry + (s32)entry->relativeColorKeys;
}
