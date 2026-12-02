#include "actor.h"
#include "game/enemy.h"

u32 Enemy_GetPartFlagS(Actor *actor, u8 idx) {
    return actor->part_defs[idx]->unk_2D_3;
}

s32 Enemy_GetSpawnGroup(Actor *actor) {
    MapSpawn *spawn;
    MapSpawn *spawn_b;
    u16 spawn_idx;
    MapObjArea **area;

    area = actor->area;
    spawn_idx = actor->spawn_index;
    if (area != NULL) {
        spawn = &(*area)->spawns[spawn_idx];
    } else {
        spawn = NULL;
    }

    if (spawn != NULL) {
        spawn_b = NULL;
        if (area != NULL) {
            spawn_b = &(*area)->spawns[spawn_idx];
        }

        return spawn_b->unk_2F;
    }

    return 0;
}
