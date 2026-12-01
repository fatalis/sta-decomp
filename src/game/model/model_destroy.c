#include "common.h"
#include "game/gfx.h"
#include "game/core.h"
#include "game/model.h"

void Mdl_DestroyInstance_0_001745D0(s32 arg0, s32 **arg1) {
    Mdl_Free_0_00170250((s32 *) arg0, (MdlRes **) **arg1);
    Pool_FreeChunk_0_001531A0(arg0 + 0x34, arg1);
}

s32 Mdl_InitPool_0_00174620(void * o_in, void * x_in) {
    u8 * o = (u8 *)o_in;
    s32 x = (s32)x_in;

    if (x == 0)
        return 0;
    if (o == NULL)
        return 0;
    *(s32 *)o = x;
    Pool_MarkDead_0_001536F0(x, o + 4);
    Pool_MarkDead_0_001536F0(x, o + 0x34);
    TexAnim_InitTables_0_001746A0();
    return 1;
}
