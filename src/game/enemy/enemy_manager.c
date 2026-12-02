#include "game/enemy.h"

void EnemyMgr_ReleaseData(Actor **handle) {
    s16 idx;

    idx = (*handle)->data_slot - 1;
    enemy_data_table.entries[idx].ref_count--;
    if (enemy_data_table.entries[idx].ref_count <= 0) {
        if (enemy_data_loading == idx && enemy_data_table.entries[idx].loaded == 0) {
            if (enemy_data_table.entries[idx].data_handle != NULL) {
                Pool_Free(enemy_pool, enemy_data_table.entries[idx].data_handle);
                enemy_data_table.entries[idx].data_handle = NULL;
            }
            if (enemy_data_loading != -1 &&
                    enemy_data_table.entries[enemy_data_loading].task != 0) {
                Res_Free(enemy_data_table.entries[enemy_data_loading].task);
                enemy_data_table.entries[enemy_data_loading].task = 0;
            }
            enemy_data_loading = -1;
        }
        enemy_data_table.entries[idx].loaded = 0;
        enemy_data_table.entries[idx].key = -1;
        enemy_data_table.entries[idx].textures = NULL;
        enemy_data_table.entries[idx].lz_pending = 0;
    }
}

/* volatile: retail reads it from memory each time it is named, in source order. */
volatile EnemyDataTable enemy_data_table;
