#include "game/ee.h"
#include "sdk/libgraph.h"

void Credits_Setup(void) {
    s32 i;
    s32 work_size;
    s32 packet_size;

    work_size = GsText_GetWorkSize(0);
    packet_size = GsText_GetPacketSize(1, 0x100);
    GsText_Init((s32)Credits_Alloc(work_size, 1), 1, 0x100);
    GsText_SetFlag(1);
    GsText_SetPacketBuf((s32)Credits_Alloc(packet_size, 1), packet_size);
    GsText_SetFont(credits_state.fonts[0]);
    sceGsSyncPath(0, 0);
    for (i = 0; i < 3; i++) {
        if (credits_state.tims[i]) {
            Gs_UploadTim(credits_state.tims[i], &credits_state.tex0[i], &credits_state.tex1[i]);
        }
    }
}
