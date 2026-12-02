#include "game/ee.h"
#include "sdk/libgraph.h"

void Credits_Setup(void) {
    s32 i;
    s32 a;
    s32 b;

    a = GsText_GetVramOffset(0);
    b = GsText_PackColor(1, 0x100);
    GsText_Init((s32)Credits_Alloc(a, 1), 1, 0x100);
    GsText_SetFlag(1);
    GsText_SetVram((s32)Credits_Alloc(b, 1), b);
    GsText_SetFont(credits_state.fonts[0]);
    sceGsSyncPath(0, 0);
    for (i = 0; i < 3; i++) {
        if (credits_state.tims[i]) {
            Gs_UploadTim(credits_state.tims[i], &credits_state.tex0[i], &credits_state.tex1[i]);
        }
    }
}
