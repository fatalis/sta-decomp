#include "common.h"
#include "game/enemy.h"

f32 Enemy_GetHomeExtent(Actor *actor) {
    return actor->enemy.home_extent;
}
