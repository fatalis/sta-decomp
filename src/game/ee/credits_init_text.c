#include "game/ee.h"

s32 Credits_GetWorkSize(s32 data) {
    CreditsFile *file = (CreditsFile *)data;
    s32 vram = GsText_GetVramOffset(0);

    return vram + GsText_PackColor(1, 0x100) + file->entry_count * sizeof(CreditsNode);
}
