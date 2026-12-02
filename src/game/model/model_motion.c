#include "game/enemy.h"

u16 Enemy_GetPartMaxValue(Actor *a, u8 part) {
    return a->part_defs[part]->max_value;
}
