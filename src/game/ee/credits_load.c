#include "game/ee.h"
#include "game/data.h"
#include "sdk/string.h"

s32 Credits_Load(s32 data_in, s32 size) {
    CreditsFile *file = (CreditsFile *)data_in;
    CreditsState *g;
    s32 i;
    u32 *h;
    u32 a, b;

    memset(&credits_load_bss_004BC2F0, 0, sizeof(CreditsState));
    if (file != NULL && size != 0) {
        credits_load_bss_004BC2F0.heap = size;
        credits_load_bss_004BC2F0.file = file;
        switch (file->unk_B) {
        case 0:
        default:
            credits_load_bss_004BC2F0.step = credits_load_sdata_00201B88;
            break;
        case 1:
            credits_load_bss_004BC2F0.step = 20.0f;
            break;
        case 2:
            credits_load_bss_004BC2F0.step = credits_load_sdata_00201B8C;
            break;
        case 3:
            credits_load_bss_004BC2F0.step = 40.0f;
            break;
        }
        g = &credits_load_bss_004BC2F0;
        if (g->file->res_offset != 0) {
            h = (u32 *)((u8 *)g->file + g->file->res_offset);
            for (i = 0; i < 3; i++) {
                if ((a = h[i + 4]) != 0 && (b = h[i]) != 0) {
                    u8 *p = (u8 *)credits_load_bss_004BC2F0.file + a;
                    u8 *q = (u8 *)*(&credits_load_bss_004BC2F0.file) + b;

                    g->fonts[i] = (GsFont *)p;
                    g->tims[i] = q;
                }
            }
            Credits_Setup();
        }
        Credits_SetSpeed(0);
        return Credits_Run();
    }
    return -1;
}
