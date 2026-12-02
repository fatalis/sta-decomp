#include "sdk/math.h"
#include "game/entity.h"

void Actor_GetYawPitch(Actor *actor, f32 *yaw, f32 *pitch) {
    Vec dir;

    Actor_GetDir(actor, &dir);
    if (yaw) {
        *yaw = atan2f(dir.x, dir.z);
    }

    if (pitch) {
        *pitch = -asinf(dir.y);
    }
}
