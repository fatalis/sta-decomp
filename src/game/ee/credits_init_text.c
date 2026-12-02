#include "game/ee.h"
#include "game/ee_types.h"

s32 Credits_InitText(s32 data) {
    CreditsFile *file = (CreditsFile *)data;
    s32 vram = GsText_GetVramOffset(0);

    return vram + GsText_PackColor(1, 0x100) + (file->unk_8 << 7);
}
