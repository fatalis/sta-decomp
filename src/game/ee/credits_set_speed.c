#include "game/ee.h"

void Credits_SetSpeed(u32 n) {
    if (n > 8) {
        n = 8;
    }
    credits_state.speed = n;
}
