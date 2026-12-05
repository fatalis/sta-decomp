#include "types.h"
#include "sdk/math.h"

f32 Approachf(f32 cur, f32 target, f32 rate) {
    f32 diff = target - cur;
    f32 step;

    if (fabsf(diff) > 0.6f) {
        step = 1.0f / rate;
        if (diff > 0.0f) {
            cur += step;
        } else {
            cur -= step;
        }

        if (diff > 0.0f) {
            if (target - cur > 0.0f) {
                /* kept for the match: removing the self-assignment changes the code */
                cur = cur;
            } else {
                cur = target;
            }
        } else {
            if (target - cur < 0.0f) {
                /* kept for the match: removing the self-assignment changes the code */
                cur = cur;
            } else {
                cur = target;
            }
        }
    } else {
        cur += diff / rate;
        if (fabsf(target - cur) < 0.003f) {
            cur = target;
        }
    }

    return cur;
}
