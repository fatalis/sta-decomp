#include "game/ee.h"

/* x, y, width, height; built from the key and copied as doublewords. */
typedef struct {
    f32 x, y, w, h;
} __attribute__((aligned(8))) RectF;
void Credits_EvalRect(u32 time, CreditsKey *key, CreditsVertex *v, u8 align) {
    Vec t;
    RectF r;

    t = Credits_InterpRect(time, key);
    r = (RectF){ t.x, t.y, t.z, t.w };
    switch (align & 0xF) {
    case 0:
    default:
        r.x -= r.w * 0.5f;
        break;
    case 1:
        break;
    case 2:
        r.x -= r.w;
        break;
    }
    switch (align >> 4) {
    case 0:
    default:
        r.y -= r.h * 0.5f;
        break;
    case 1:
        break;
    case 2:
        r.y -= r.h;
        break;
    }
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].w = v[1].w = v[2].w = v[3].w = 1.0f;
    v[0].pos.x = v[2].pos.x = r.x + -0.5f;
    v[1].pos.x = v[3].pos.x = r.x + r.w + -0.5f;
    v[0].pos.y = v[1].pos.y = r.y + -0.5f;
    v[2].pos.y = v[3].pos.y = r.y + r.h + -0.5f;
}
