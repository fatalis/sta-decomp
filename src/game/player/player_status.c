#include "game/input.h"
#include "game/player.h"
#include "game/sound.h"

void Player_UpdateStatusSounds(void) {
    StatusSeInterval intervals;
    ActorCtl *ctl;
    PlayerData *pd;
    u32 dark_level;
    s8 status;
    PlayerData *pd2;
    s32 low_hp;
    s32 hp;
    s32 vol;

    ctl = Player_GetBodyState();
    intervals = status_se_intervals;
    if (ctl != 0) {
        pd = PlayerData_Get();
        if (pd->immunity[2] == 0 && pd->status[2] != 0) {
            dark_level = pd->status[2] >> 24;
        } else {
            dark_level = 0;
        }
        if (dark_level != 0 && frame_counter % intervals.w[dark_level - 1] == 0) {
            Player_PlayStatusSe(2);
        }
        status = ctl->worst_status;
        if (status != -1) {
            if (frame_counter % intervals.w[ctl->worst_status_level - 1] == 0) {
                Player_PlayStatusSe(status);
            }
        }
        pd2 = ctl->status;
        low_hp = 0.3f * pd2->summary.hp_max;
        if (low_hp == 0) {
            low_hp = 1;
        }
        hp = pd2->summary.hp;
        if (hp <= low_hp) {
            vol = 0x7F - (hp << 6) / low_hp;
            if (frame_counter % (hp * 10 / low_hp + 20) == 0) {
                Snd_PlaySe(300, vol);
                Vibe_StartA(0.8f, 1.0f, 0.0f, 0.2f, 2.0f);
            }
        }
    }
}

StatusSeInterval status_se_intervals = { .w = { 90, 45 } };
