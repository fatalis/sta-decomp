#include "common.h"

f32 Lerpf(f32 a, f32 b, f32 t) {
    return a + (t * (b - a));
}
