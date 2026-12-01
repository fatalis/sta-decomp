#include "common.h"
#include "game/save.h"
/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_004A4980[0x438];

void Save_StartNewGame(s32 unused0) {
    Save_BuildGame(D_004A4980);
    PlayerData_InitNew();
    PlayTime_Reset();
}
