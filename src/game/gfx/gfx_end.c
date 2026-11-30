#include "common.h"
#include "game/gfx.h"
Qword *GsPkt_Alloc_3_00154A80(s32);
void Gfx_EndScene_0_001741D0(void) {
    Qword q;
    Qword *p;
    q.q = 0;
    GsPkt_EndLayerEx_0_001559C0(0);
    p = GsPkt_Alloc_3_00154A80(1);
    q.w[0] = 0x10000000;
    q.w[2] = 0x30000C0;
    q.w[3] = 0x2000144;
    p[0] = q;
    GsPkt_CloseChain_1_001549D0();
    GsPkt_EndLayer_1_00155900();
}

