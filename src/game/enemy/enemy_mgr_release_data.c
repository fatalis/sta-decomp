#include "game/enemy.h"

void EnemyMgr_RequestData(Actor **handle) {
    Actor *actor = *handle;
    s16 key = actor->id;
    s32 i;

    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (key == enemy_data_table.entries[i].key) {
            break;
        }
    }
    if (i != ENEMY_DATA_CAPACITY) {
        actor->data_handle = enemy_data_table.entries[i].data_handle;
        actor->awaiting_data = 1;
        actor->data_slot = i + 1;
        return;
    }
    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (enemy_data_table.entries[i].key == -1) {
            break;
        }
    }
    /* also when no entry is free (i == ENEMY_DATA_CAPACITY): past the table */
    enemy_data_table.entries[i].key = key;
    enemy_data_table.entries[i].loaded = 0;
    enemy_data_table.entries[i].lz_pending = 0;
    actor->data_handle = 0;
    actor->awaiting_data = 1;
    actor->data_slot = i + 1;
}
