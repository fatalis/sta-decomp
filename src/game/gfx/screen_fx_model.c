#include "game/gfx.h"

extern s8 D_33C0[];

void ScreenFx_DrawModelOverlay(MdlOverlay *ov) {
    Qword ref_tag;
    Qword mscal_tag;
    s8 *rec = (s8 *)ov->kagg;
    s32 reloc;
    u128 *dst;

    if (ov->model->kagg_count != 0) {
        if (*(s32 *)(rec + 4) != 0) {
            goto setup;
        }
        return;
loop:
        do {
            reloc = ov->reloc;
            dst = (u128 *)GsPkt_Alloc(1);
            ref_tag.q = 0;
            ref_tag.w[0] = *(u32 *)rec | 0x30000000;
            ref_tag.w[1] = (u32)(rec + 0x10) + reloc;
            *dst = ref_tag.q;
            GsPkt_Commit();
            Tex_FlushAll();
            ScreenFx_DrawSprite((Word2 *)(rec), offscreen_w, offscreen_h, ov);
            dst = (u128 *)GsPkt_Alloc(1);
            *dst = mscal_tag.q;
            GsPkt_Commit();
            Tex_FlushAll();
            if (*(s32 *)(rec + 8) == 0) {
                break;
            }
            rec += *(s32 *)(rec + 8);
        } while (*(s32 *)(rec + 4) != 0);
        return;
setup:
        mscal_tag.q = 0;
        mscal_tag.w[0] = 0x10000000;
        mscal_tag.w[3] = 0x10000000;
        mscal_tag.w[2] = ((u32)D_33C0 >> 3) | 0x15000000;
        goto loop;
    }
end:;
}
