#include "game/ee.h"


s32 Mc_StartWrite_1_001D6A80(s32 a_in, s32 b_in, char * c_in, void * d_in, u32 e_in) {
    u32 a = (u32)a_in;
    u32 b = (u32)b_in;
    s32 c = (s32)c_in;
    s32 d = (s32)d_in;
    s32 e = (s32)e_in;

    if (gMcState_004B63B8.cmd != 0)
        return 1;
    if (a >= 3)
        return -1;
    if (b >= 5)
        return -1;
    gMcState_004B63B8.cmd = 7;
    gMcState_004B63B8.x90 = 0;
    gMcState_004B63B8.step = 0;
    gMcState_004B63B8.port = a;
    gMcState_004B63B8.slot = b;
    gMcState_004B63B8.name = c;
    gMcState_004B63B8.xB8 = d;
    gMcState_004B63B8.size = e;
    gMcState_004B63B8.err = 0x3C;
    return 0;
}
