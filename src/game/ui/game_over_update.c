#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"

s32 Strm_PlayFile(s32, s32, s32);

const s8 D_001FD680[0x13] = "\\TARGET\\STA_GO.ADX\000";

extern f32 game_over_reset_sbss_0020221C;

void GameOver_Update(MenuEvent *arg0) {
    s32 b;

    switch (arg0->event) {
    case 0x19:
        game_over_update_sbss_0020220C = 0;
        game_over_reset_sbss_00202214 = 0;
        game_over_reset_sbss_00202218 = 0;
        Snd_StopAll();
        Strm_PlayFile((s32)D_001FD680, 0, 0);
    }
    if (game_over_reset_sbss_00202210 == 2 && arg0->event == 0x16) {
        if (!arg0->unk_14.f.b0) {
            b = arg0->buttons;
            if (b & 0x10) {
                game_over_reset_sbss_0020221C = 0.0f;
                game_over_update_sbss_0020220C = !game_over_update_sbss_0020220C;
                Snd_PlaySe(0x66, arg0->se_volume);
            } else if (b & 0x40) {
                game_over_reset_sbss_0020221C = 0.0f;
                game_over_update_sbss_0020220C = !game_over_update_sbss_0020220C;
                Snd_PlaySe(0x66, arg0->se_volume);
            } else if (b & 0x2000) {
                if (game_over_update_sbss_0020220C == 0) {
                    arg0->unk_14.f.b0 = 1;
                    game_over_reset_sbss_00202210 = 0;
                } else {
                    arg0->unk_8 = 9;
                    MenuStack_Push(0x28);
                    Loading_SetVisible(0);
                    arg0->buttons = 0;
                    arg0->event = 0x1A;
                    game_over_reset_sbss_00202210 = 1;
                }
                Strm_SetFadeStep(-0x222);
                Snd_PlaySe(0x67, arg0->se_volume);
            }
        }
        game_over_reset_sbss_0020221C = Approachf(game_over_reset_sbss_0020221C, 1.0f, 3.5f);
    }
}
