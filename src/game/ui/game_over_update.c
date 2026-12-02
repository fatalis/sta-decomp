#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"

const char game_over_adx_path[0x13] = "\\TARGET\\STA_GO.ADX\000";

void GameOver_Update(MenuEvent *ev) {
    s32 buttons;

    switch (ev->event) {
    case 0x19:
        game_over_cursor = 0;
        game_over_dim_time = 0;
        game_over_text_alpha = 0;
        Snd_StopAll();
        Strm_PlayFile(game_over_adx_path, 0, 0);
    }
    if (game_over_state == 2 && ev->event == 0x16) {
        if (!ev->unk_14.f.b0) {
            buttons = ev->buttons;
            if (buttons & 0x10) {
                game_over_cursor_alpha = 0.0f;
                game_over_cursor = !game_over_cursor;
                Snd_PlaySe(0x66, ev->se_volume);
            } else if (buttons & 0x40) {
                game_over_cursor_alpha = 0.0f;
                game_over_cursor = !game_over_cursor;
                Snd_PlaySe(0x66, ev->se_volume);
            } else if (buttons & 0x2000) {
                if (game_over_cursor == 0) {
                    ev->unk_14.f.b0 = 1;
                    game_over_state = 0;
                } else {
                    ev->menu = 9;
                    MenuStack_Push(0x28);
                    Option_SetFirstSetup(0);
                    ev->buttons = 0;
                    ev->event = 0x1A;
                    game_over_state = 1;
                }
                Strm_SetFadeStep(-0x222);
                Snd_PlaySe(0x67, ev->se_volume);
            }
        }
        game_over_cursor_alpha = Approachf(game_over_cursor_alpha, 1.0f, 3.5f);
    }
}
