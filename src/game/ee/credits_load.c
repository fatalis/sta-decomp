#include "game/ee.h"
#include "sdk/string.h"

s32 Credits_Load(CreditsFile *file, s32 work) {
    CreditsState *state;
    s32 i;
    u32 *res;
    u32 font_off, tim_off;

    memset(&credits_state, 0, sizeof(CreditsState));
    if (file != NULL && work != 0) {
        credits_state.heap = work;
        credits_state.file = file;
        switch (file->unk_B) {
        case 0:
        default:
            credits_state.step = credits_load_sdata_00201B88;
            break;
        case 1:
            credits_state.step = 20.0f;
            break;
        case 2:
            credits_state.step = credits_load_sdata_00201B8C;
            break;
        case 3:
            credits_state.step = 40.0f;
            break;
        }
        state = &credits_state;
        if (state->file->res_offset != 0) {
            res = (u32 *)((u8 *)state->file + state->file->res_offset);
            for (i = 0; i < 3; i++) {
                if ((font_off = res[i + 4]) != 0 && (tim_off = res[i]) != 0) {
                    u8 *font = (u8 *)credits_state.file + font_off;
                    /* Read through its address: retail loads the file pointer again here. */
                    u8 *tim = (u8 *)*(&credits_state.file) + tim_off;

                    state->fonts[i] = (GsFont *)font;
                    state->tims[i] = tim;
                }
            }
            Credits_Setup();
        }
        Credits_SetSpeed(0);
        return Credits_Run();
    }
    return -1;
}
