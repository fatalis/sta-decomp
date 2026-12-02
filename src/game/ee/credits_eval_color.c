#include "game/ee.h"

void Credits_EvalColor(u32 time, CreditsKey *key, CreditsVertex *v) {
    Color t;
    u32 c;

    t = Credits_InterpColor(time, key);
    c = (t.a << 24) | (t.r << 16) | (t.g << 8) | t.b;
    v[3].color = c;
    v[2].color = c;
    v[1].color = c;
    v[0].color = c;
}
