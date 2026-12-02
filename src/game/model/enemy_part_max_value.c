#include "game/enemy.h"

u16 Enemy_GetPartMaxValue(Actor *actor, u8 part) {
    return actor->part_defs[part]->max_value;
}
