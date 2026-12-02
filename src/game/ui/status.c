#include "game/player.h"
#include "game/ui.h"
#include "game/math.h"

static void Status_DrawStats(f32 angle, MenuEvent *ev);

void Status_Draw(MenuEvent *ev) {
    UiColor col;

    Menu_ShowSwingLists(0xC);
    if (!(status_angle <= -2.49f)) {
        Status_DrawStats(status_angle, ev);
    }
    if (ev->menu == 0x14) {
        status_angle = Approachf(status_angle, -0.02f, 3.5f);
        col.w = 0x80FFFFFF;
        if (pause_menu_state.cursor >= 0) {
            Text_Draw(622.0f, 17.0f, Msg_GetText(pause_menu_state.cursor + 0xA), 2, col, 1.0f);
        }
    } else {
        status_angle = Approachf(status_angle, -2.99f, 3.5f);
    }
}

static void Status_DrawStats(f32 angle, MenuEvent *ev) {
    s32 weight;
    s32 hp_max;
    s32 mp_max;
    PlayerSummary summary;
    StatSet stats;
    StatSet attack;
    StatSet stats_diff;
    StatSet attack_diff;
    ActorCtl *ctl;
    s32 i;

    PlayerData_Get();
    ctl = Player_GetCtl();
    summary = PlayerData_Get()->summary;
    if (Player_Exists()) {
        stats_diff = *(StatSet *)ctl->stats;
        *(Float4 *)&attack_diff = *(Float4 *)ctl->attack;
        Player_CalcStats(stats.v, attack.v, &weight, &hp_max, &mp_max, -1, 0, 0);
    } else {
        return;
    }
    for (i = 0; i < 8; i++) {
        stats_diff.v[7 - i] -= stats.v[7 - i];
        attack_diff.v[7 - i] -= attack.v[7 - i];
    }
    Menu_DrawStatRing(angle, &stats, &attack, &stats_diff, &attack_diff);
    Menu_SetHpMpDiff(0, 0);
    Menu_DrawHpMpRing(angle, &summary);
    Menu_DrawWeightRing(angle, ctl);
    UiAnim_UpdateAll();
    Menu_DrawFrame(angle, 1, 5, pause_menu_state.cursor);
}

f32 status_angle = -2.99f;
