#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"

void Vec_GetYawPitchBetween(Vec *from, Vec *dir, Vec *to, f32 *out_yaw, f32 *out_pitch) {
    f32 *from_f = (f32 *)from;
    f32 *dir_f = (f32 *)dir;
    f32 *to_f = (f32 *)to;
    Vec delta;
    f32 dir_yaw, dir_pitch, yaw, pitch, diff, wrapped;

    sceVu0SubVector(&delta, to_f, from_f);
    sceVu0Normalize(&delta, &delta);
    dir_yaw = atan2f(dir_f[0], dir_f[2]);
    dir_pitch = -asinf(dir_f[1]);
    yaw = atan2f(delta.x, delta.z);
    pitch = -asinf(delta.y);
    if (out_yaw != NULL) {
        diff = yaw - dir_yaw;
        wrapped = diff - TWO_PI * (s32)(diff / TWO_PI);
        if (wrapped > PI) {
            wrapped -= TWO_PI;
        } else if (wrapped < -PI) {
            wrapped += TWO_PI;
        }
        *out_yaw = wrapped;
    }
    if (out_pitch != NULL) {
        diff = pitch - dir_pitch;
        wrapped = diff - TWO_PI * (s32)(diff / TWO_PI);
        if (wrapped > PI) {
            wrapped -= TWO_PI;
        } else if (wrapped < -PI) {
            wrapped += TWO_PI;
        }
        *out_pitch = wrapped;
    }
}
