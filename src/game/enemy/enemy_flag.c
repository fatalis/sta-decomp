#include "actor.h"
#include "game/enemy.h"

u32 Enemy_GetPartFlagS(Actor *o, u8 i) {
    return o->part_defs[i]->unk_2D_3;
}

s32 Enemy_GetMotionFrame(Actor *arg0) {
    MapSpawn *s;
    MapSpawn *t;
    u16 i;
    MapObjArea **area;

    area = arg0->area;
    i = arg0->spawn_index;
    if (area != NULL) {
        s = &(*area)->spawns[i];
    } else {
        s = NULL;
    }
    if (s != NULL) {
        t = NULL;
        if (area != NULL) {
            t = &(*area)->spawns[i];
        }
        return t->unk_2F;
    }
    return 0;
}
