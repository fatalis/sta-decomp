#include "game/gfx.h"

void Gfx_EndScene(void) {
    Qword tag;
    Qword *dst;

    tag.q = 0;
    GsPkt_PushLayer(0);
    dst = (Qword *)GsPkt_Alloc(1);
    tag.w[0] = 0x10000000;
    tag.w[2] = 0x30000C0;
    tag.w[3] = 0x2000144;
    dst[0] = tag;
    GsPkt_CloseChain();
    GsPkt_EndLayer();
}
