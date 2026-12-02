#include "common.h"
#include "game/save.h"
#include "game/player.h"

void Player_SetNewGamePlus(s32 arg0) {
    PlayerData *p;

    p = PlayerData_Get();
    if (p != NULL) {
        p->summary.new_game_plus = arg0;
    }
    save_data->player.summary.new_game_plus = arg0;
}
