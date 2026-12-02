#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

void Vram_Clear(s32 y, s32 end) {
    sceGsLoadImage load;
    u8 zeros[0x10000];

    memset(zeros, 0, 0x10000);
    for (; y < end; y += 0x100) {
        sceGsSetDefLoadImage(&load, y, 2, 0, 0, 0, 0x80, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&load, zeros);
        sceGsSyncPath(0, 0);
    }
}
