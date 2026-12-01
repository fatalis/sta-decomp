#include "game/effect.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/map.h"

s32 Map_LineTest(Vec *a0, Vec *a1, u8 flags, u8 a3, s32 t0, Vec *out) {
    CollHit h1;
    CollHit h2;
    Vec d1;
    Vec d2;
    s32 r1;
    s32 r2;
    f32 l;

    r1 = (flags & 1) ? Map_RaycastCapsule(a0, a1, a3, t0, &h1) : 0;
    r2 = (flags & 2) ? Map_RaycastSegment(a0, a1, a3, t0, &h2) : 0;
    if (r1 && r2) {
        sceVu0SubVector(&d1, &h1.contact[0], a0);
        d1.w = 0.0f;
        sceVu0SubVector(&d2, &h2.contact[0], a0);
        d2.w = 0.0f;
        l = sqrtf(sceVu0InnerProduct(&d2, &d2));
        if (l < sqrtf(sceVu0InnerProduct(&d1, &d1))) {
            sceVu0CopyVector(out, &h2.contact[0]);
        } else {
            sceVu0CopyVector(out, &h1.contact[0]);
        }
        out->w = 1.0f;
    } else if (r1) {
        sceVu0CopyVector(out, &h1.contact[0]);
    } else if (r2) {
        sceVu0CopyVector(out, &h2.contact[0]);
    }
    return r1 || r2;
}
