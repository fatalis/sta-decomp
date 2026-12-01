#include "game/input.h"
#include "game/player.h"
#include "game/sound.h"

void Player_UpdateStatusEffects(void) {
    StatusSeInterval t;
    ActorCtl *s0;
    PlayerData *p;
    u32 v;
    s8 a;
    PlayerData *q;
    s32 n;
    s32 m;
    s32 vol;

    s0 = Player_GetBodyState();
    t = player_status_sdata_00201E30;
    if (s0 != 0) {
        p = PlayerData_Get();
        if (p->immunity[2] == 0 && p->status[2] != 0) {
            v = p->status[2] >> 24;
        } else {
            v = 0;
        }
        if (v != 0 && frame_counter % t.w[v - 1] == 0) {
            Player_PlayStatusSe(2);
        }
        a = s0->worst_status;
        if (a != -1) {
            if (frame_counter % t.w[s0->worst_status_level - 1] == 0) {
                Player_PlayStatusSe(a);
            }
        }
        q = s0->status;
        n = 0.3f * q->summary.hp_max;
        if (n == 0) {
            n = 1;
        }
        m = q->summary.hp;
        if (m <= n) {
            vol = 0x7F - (m << 6) / n;
            if (frame_counter % (m * 10 / n + 20) == 0) {
                Snd_PlaySe(300, vol);
                Vibe_StartA(0.8f, 1.0f, 0.0f, 0.2f, 2.0f);
            }
        }
    }
}

StatusSeInterval player_status_sdata_00201E30 = { .w = { 90, 45 } };
