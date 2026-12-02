#include "game/ee.h"

/* x, y, width, height; built from the key and copied as doublewords. */
/* 8-aligned: retail copies it with doubleword moves (ld/sd). */
typedef struct {
    f32 x, y, w, h;
} __attribute__((aligned(8))) RectF;
void Credits_EvalRect(u32 time, CreditsKey *key, CreditsVertex *verts, u8 align) {
    Vec value;
    RectF rect;

    value = Credits_InterpRect(time, key);
    rect = (RectF){ value.x, value.y, value.z, value.w };
    switch (align & 0xF) {
    case 0:
    default:
        rect.x -= rect.w * 0.5f;
        break;
    case 1:
        break;
    case 2:
        rect.x -= rect.w;
        break;
    }
    switch (align >> 4) {
    case 0:
    default:
        rect.y -= rect.h * 0.5f;
        break;
    case 1:
        break;
    case 2:
        rect.y -= rect.h;
        break;
    }
    verts[0].z = verts[1].z = verts[2].z = verts[3].z = 0.0f;
    verts[0].w = verts[1].w = verts[2].w = verts[3].w = 1.0f;
    verts[0].pos.x = verts[2].pos.x = rect.x + -0.5f;
    verts[1].pos.x = verts[3].pos.x = rect.x + rect.w + -0.5f;
    verts[0].pos.y = verts[1].pos.y = rect.y + -0.5f;
    verts[2].pos.y = verts[3].pos.y = rect.y + rect.h + -0.5f;
}
