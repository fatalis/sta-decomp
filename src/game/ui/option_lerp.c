#include "sdk/math.h"
#include "game/ui.h"
#include "game/sound.h"

s32 option_close_done;
s32 option_back_done;

void Option_LerpLayout(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;
    f32 diff;
    f32 half;
    f32 home;

    UiAnim_Get(0xD, &anim);
    if (option_list_mode == 1) {
        if (row < option_menu.cursor) {
            diff = draw->keys[draw->key_count - 1].t - option_list_pos[row];
            half = 0.5f * diff;
            if (!(fabsf(diff) <= 0.01f)) {
                option_list_pos[row] = draw->t = half + option_list_pos[row];
            } else {
                draw->t = option_list_pos[row];
            }
        } else if (row > option_menu.cursor) {
            diff = draw->keys[0].t - option_list_pos[row];
            half = 0.5f * diff;
            if (!(fabsf(diff) <= 0.01f)) {
                option_list_pos[row] = draw->t = half + option_list_pos[row];
            } else {
                draw->t = option_list_pos[row];
            }
        } else {
            anim->delta = 0.5f * (anim->target - list->pos);
            if (!(fabsf(anim->target - list->pos) <= 0.01f)) {
                list->pos = list->pos + anim->delta;
            }
            option_list_pos[row] = draw->t = list->pos - (f32)row;
        }
    } else if (option_list_mode == 2) {
        if (row == 0) {
            option_back_done = 1;
        }
        if (row != option_menu.cursor) {
            if (option_menu.cursor - row + 2 >= 0) {
                diff = (list->pos - (f32)row) - option_list_pos[row];
                half = 0.5f * diff;
                if (!(fabsf(diff) <= 0.01f)) {
                    option_list_pos[row] = draw->t = half + option_list_pos[row];
                    option_back_done = 0;
                } else {
                    draw->t = option_list_pos[row];
                }
            }
        } else {
            draw->t = option_list_pos[row];
        }
        if (row == list->count - 1 && option_back_done) {
            option_list_mode = 0;
        }
    } else if (option_list_mode == 3) {
        home = draw->keys[0].t;
        if (row == 0) {
            option_close_done = 1;
        }
        if (option_list_pos[row] < 1.99f && !(option_list_pos[row] <= home + 0.01f)) {
            diff = home - option_list_pos[row];
            half = 0.5f * diff;
            if (!(fabsf(diff) <= 0.01f)) {
                option_list_pos[row] = draw->t = half + option_list_pos[row];
                option_close_done = 0;
            } else {
                draw->t = option_list_pos[row];
            }
        } else {
            draw->t = option_list_pos[row];
        }
        if (row == list->count - 1 && option_close_done) {
            option_list_mode = 0;
            list->pos = home;
            anim->target = home;
        }
    } else {
        draw->t = list->pos - (f32)row;
    }
}

void Option_CloseSetupNotice(MenuEvent *ev) {
    if (ev->buttons & 0x2000) {
        option_menu.flags.f.b3 = 0;
        ev->dialog = 2;
        ev->event = 0x16;
        ev->buttons = 0;
        Snd_PlaySe(0x67, ev->se_volume);
    }
}
