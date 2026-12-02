#include "sdk/math.h"
#include "game/entity.h"

void Actor_GetYawPitch(void *actor, void *yaw_in, void *pitch_in) {
    f32 *yaw = (f32 *)yaw_in;
    f32 *pitch = (f32 *)pitch_in;
    f32 dir[4];

    Actor_GetDir(actor, dir);
    if (yaw) {
        *yaw = atan2f(dir[0], dir[2]);
    }
    if (pitch) {
        *pitch = -asinf(dir[1]);
    }
}
