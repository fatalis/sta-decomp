#include "common.h"

f32 Angle_Wrap2Pi(f32 angle) {
    angle -= TWO_PI * (s32)(angle / TWO_PI);
    if (angle < 0.0f) {
        angle += TWO_PI;
    }

    return angle;
}
