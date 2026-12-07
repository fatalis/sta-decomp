#include "actor.h"
#include "game/enemy.h"

u32 Enemy_IsPartFatal(Actor *actor, u8 idx) {
    return actor->part_defs[idx]->fatal_when_broken;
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

        return spawn_b->spawn_group;
    }

    return 0;
}
