#include "game/ee.h"

s32 Credits_GetWorkSize(s32 data) {
    CreditsFile *file = (CreditsFile *)data;
    s32 vram = GsText_GetWorkSize(0);

    return vram + GsText_GetPacketSize(1, 0x100) + file->entry_count * sizeof(CreditsNode);
}
