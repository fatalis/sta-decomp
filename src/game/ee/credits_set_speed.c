#include "game/ee.h"

void Credits_SetSpeed(u32 speed) {
    if (speed > 8) {
        speed = 8;
    }
    credits_state.speed = speed;
}
