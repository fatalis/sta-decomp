#include "common.h"
#include "game/save.h"
#include "game/player.h"

void Player_SetNewGamePlus(s32 value) {
    PlayerData *pd;

    pd = PlayerData_Get();
    if (pd != NULL) {
        pd->summary.new_game_plus = value;
    }
    save_data->player.summary.new_game_plus = value;
}
