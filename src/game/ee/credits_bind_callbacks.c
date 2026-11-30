#include "game/ee.h"

void Credits_BindCallbacks_1_001E4080(CreditsNode *node) {
    CreditsEntry *entry = node->entry;
    u8 *rectKeys;
    u16 **textField = &node->text;
    u16 *text = (u16 *)((u8 *)entry + entry->textOffset);

    node->update = CreditsCb_DrawSprites_0_001E4318;
    *textField = text;
    node->draw = CreditsCb_DrawText_0_001E4518;
    rectKeys = (u8 *)entry + entry->rectOffset;
    node->skipDraw = 1;
    node->rectKeys = rectKeys;
    node->colorKeys = (u8 *)entry + (s32)entry->relativeColorKeys;
}
