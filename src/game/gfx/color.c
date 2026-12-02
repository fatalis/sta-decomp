#include "types.h"
#include "sdk/math.h"
#include "game/gfx.h"

void Color_Double(f32 unused, u8 *c) {
    s32 v;

    v = (c[0] * 256) / 128;
    c[0] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
    v = (c[1] * 256) / 128;
    c[1] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
    v = (c[2] * 256) / 128;
    c[2] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
}

void Color_Pulse(f32 t, u8 *c) {
    s32 level = 96.0f + fabsf(128.0f * sinf(0.05f * t));

    c[0] = c[0] * level / 128;
    c[1] = c[1] * level / 128;
    c[2] = c[2] * level / 128;
}

void Color_PulseB(f32 t, u8 *c) {
    s32 level = fabsf(128.0f * sinf(0.05f * t));

    c[3] = c[3] * level / 128;
}
