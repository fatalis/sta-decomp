#include "common.h"
#include "game/player.h"

void Player_AddBaseStats(u16 *add) {
    ActorCtl *ctl;
    PlayerData *pd;
    s32 i;

    pd = PlayerData_Get();
    for (i = 0; i < 8; i++) {
        pd->stats[i] += add[i];
        if ((s16)pd->stats[i] < 0) {
            pd->stats[i] = 0;
        }
        if ((s16)pd->stats[i] > 999) {
            pd->stats[i] = 999;
        }
    }
    Player_RecalcStats(3);
    ctl = Player_GetBodyState();
    if (ctl != NULL) {
        Player_SetupAttackGauge(ctl, 0);
        Player_SetupMagicGauge(ctl, 0);
    }
}

s32 PlayerData_GetCunes(void) {
    return (s16)PlayerData_Get()->inventory[1].count;
}
