#include "common.h"
#include "game/player.h"
#include "game/save.h"

SaveData save_image;

void Save_StartNewGame(s32 unused0) {
    Save_BuildGame(&save_image);
    PlayerData_InitNew();
    PlayTime_Reset();
}
