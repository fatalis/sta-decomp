#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

void Vram_Clear(s32 y, s32 end) {
    sceGsLoadImage li;
    u8 buf[0x10000];

    memset(buf, 0, 0x10000);
    for (; y < end; y += 0x100) {
        sceGsSetDefLoadImage(&li, y, 2, 0, 0, 0, 0x80, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&li, buf);
        sceGsSyncPath(0, 0);
    }
}
