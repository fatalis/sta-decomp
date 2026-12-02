#include "game/core.h"
#include "game/data.h"
#include "actor.h"
#include "game/enemy.h"

void EnemyMgr_FreeSlot(Actor **arg0) {
    s16 idx;

    idx = ((Actor *)*arg0)->data_slot - 1;
    enemy_data_tbl_004A43B0.entries[idx].refCount--;
    if (enemy_data_tbl_004A43B0.entries[idx].refCount <= 0) {
        if (enemy_mgr_update_sdata_00201DA8 == idx &&
                enemy_data_tbl_004A43B0.entries[idx].loaded == 0) {
            if (enemy_data_tbl_004A43B0.entries[idx].dataHandle != NULL) {
                Pool_Free(
                        enemy_list_sbss_00202278, enemy_data_tbl_004A43B0.entries[idx].dataHandle);
                enemy_data_tbl_004A43B0.entries[idx].dataHandle = NULL;
            }
            if (enemy_mgr_update_sdata_00201DA8 != -1 &&
                    enemy_data_tbl_004A43B0.entries[enemy_mgr_update_sdata_00201DA8].task != 0) {
                Task_RunWrap(enemy_data_tbl_004A43B0.entries[enemy_mgr_update_sdata_00201DA8].task);
                enemy_data_tbl_004A43B0.entries[enemy_mgr_update_sdata_00201DA8].task = 0;
            }
            enemy_mgr_update_sdata_00201DA8 = -1;
        }
        enemy_data_tbl_004A43B0.entries[idx].loaded = 0;
        enemy_data_tbl_004A43B0.entries[idx].key = -1;
        enemy_data_tbl_004A43B0.entries[idx].textures = 0;
        enemy_data_tbl_004A43B0.entries[idx].transferPending = 0;
    }
}

/* .bss */
volatile EnemyDataTable enemy_data_tbl_004A43B0;
