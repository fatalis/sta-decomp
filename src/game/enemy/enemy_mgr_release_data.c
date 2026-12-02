#include "game/enemy.h"

void EnemyMgr_ReleaseData(Actor **handle) {
    Actor *data = *handle;
    s16 key = data->id;
    s32 i;

    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (key == enemy_data_tbl_004A43B0.entries[i].key) {
            break;
        }
    }
    if (i != ENEMY_DATA_CAPACITY) {
        data->data_handle = enemy_data_tbl_004A43B0.entries[i].dataHandle;
        data->unk_5A0_1 = 1;
        data->data_slot = i + 1;
        return;
    }
    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (enemy_data_tbl_004A43B0.entries[i].key == -1) {
            break;
        }
    }
    /* also when no entry is free (i == ENEMY_DATA_CAPACITY): past the table */
    enemy_data_tbl_004A43B0.entries[i].key = key;
    enemy_data_tbl_004A43B0.entries[i].loaded = 0;
    enemy_data_tbl_004A43B0.entries[i].transferPending = 0;
    data->data_handle = 0;
    data->unk_5A0_1 = 1;
    data->data_slot = i + 1;
}
