#include "game/effect.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/map.h"

s32 Map_LineTest(Vec *start, Vec *end, u8 flags, u8 mask, s32 first_hit, Vec *out) {
    CollHit capsule_hit;
    CollHit segment_hit;
    Vec to_capsule;
    Vec to_segment;
    s32 capsule_found;
    s32 segment_found;
    f32 segment_dist;

    capsule_found = (flags & 1) ? Map_RaycastCapsule(start, end, mask, first_hit, &capsule_hit) : 0;
    segment_found = (flags & 2) ? Map_RaycastSegment(start, end, mask, first_hit, &segment_hit) : 0;
    if (capsule_found && segment_found) {
        sceVu0SubVector(&to_capsule, capsule_hit.contact[0], start);
        to_capsule.w = 0.0f;
        sceVu0SubVector(&to_segment, segment_hit.contact[0], start);
        to_segment.w = 0.0f;
        segment_dist = sqrtf(sceVu0InnerProduct(&to_segment, &to_segment));
        if (segment_dist < sqrtf(sceVu0InnerProduct(&to_capsule, &to_capsule))) {
            sceVu0CopyVector(out, segment_hit.contact[0]);
        } else {
            sceVu0CopyVector(out, capsule_hit.contact[0]);
        }
        out->w = 1.0f;
    } else if (capsule_found) {
        sceVu0CopyVector(out, capsule_hit.contact[0]);
    } else if (segment_found) {
        sceVu0CopyVector(out, segment_hit.contact[0]);
    }
    return capsule_found || segment_found;
}
