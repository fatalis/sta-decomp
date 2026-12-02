#include "game/ee.h"

void Credits_EvalColor(u32 time, CreditsKey *key, CreditsVertex *verts) {
    Color color;
    u32 packed;

    color = Credits_InterpColor(time, key);
    packed = (color.a << 24) | (color.r << 16) | (color.g << 8) | color.b;
    verts[3].color = packed;
    verts[2].color = packed;
    verts[1].color = packed;
    verts[0].color = packed;
}
