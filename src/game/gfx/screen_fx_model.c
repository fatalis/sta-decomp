#include "game/gfx.h"

void ScreenFx_DrawModelOverlay(MdlOverlay *ov) {
    Qword ref_tag;
    Qword mscal_tag;
    MdlKagg *rec = (MdlKagg *)ov->kagg;
    s32 reloc;
    u128 *dst;

    if (ov->model->kagg_count != 0) {
        if (rec->count != 0) {
            goto setup;
        }
        return;
loop:
        do {
            reloc = ov->reloc;
            dst = GsPkt_Alloc(1);
            ref_tag.q = 0;
            ref_tag.w[0] = rec->qwc | 0x30000000;
            ref_tag.w[1] = (u32)(rec + 1) + reloc;
            *dst = ref_tag.q;
            GsPkt_Commit();
            Tex_FlushAll();
            ScreenFx_DrawSprite(rec, offscreen_w, offscreen_h, ov);
            dst = GsPkt_Alloc(1);
            *dst = mscal_tag.q;
            GsPkt_Commit();
            Tex_FlushAll();
            if (rec->next == 0) {
                break;
            }
            rec = (MdlKagg *)((u8 *)rec + rec->next);
        } while (rec->count != 0);
        return;
setup:
        mscal_tag.q = 0;
        mscal_tag.w[0] = 0x10000000;
        mscal_tag.w[3] = 0x10000000;
        mscal_tag.w[2] = ((u32)vu1_screen_model_entry >> 3) | 0x15000000;
        goto loop;
    }
end:;
}
