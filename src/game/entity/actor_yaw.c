#include "sdk/math.h"
#include "game/entity.h"

void Actor_GetYawPitch(Actor *actor, f32 *yaw, f32 *pitch) {
    f32 dir[4];

    Actor_GetDir(actor, dir);
    if (yaw) {
        *yaw = atan2f(dir[0], dir[2]);
    }

    if (pitch) {
        *pitch = -asinf(dir[1]);
    }
}
