#include "common.h"
#include "sdk/math.h"

void Actor_GetDir_1_001465C0(void *a, f32 *v);

void Actor_GetYawPitch_1_00145F40(void *a, f32 *yaw, f32 *pitch)
{
    f32 v[4];
    Actor_GetDir_1_001465C0(a, v);
    if (yaw)
        *yaw = atan2f(v[0], v[2]);
    if (pitch)
        *pitch = -asinf(v[1]);
}
