#include "game/map.h"
#include "game/vu0.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"

static inline void Map_DistInline(Vec *out, Vec *a, Vec *b) {
    VU0_DIST(out, a, b);
}

s32 Map_RaycastSegment(Vec *start_in, Vec *end, u8 mask, s32 first_hit, CollHit *out_in) {
    f32 dist[2];
    s32 found[2];
    CollHit hits[2];
    Vec seg[2];
    CollHit cur;
    Vec delta;
    CollHit *out;
    s32 i;
    Vec *start;
    s32 j;
    s32 count;
    MapObjArea ***handle;
    s32 *found_p;
    CollHit *hit_p;
    f32 *dist_p;
    f32 min;
    CollHit *nearest;
    MapObjArea *area;
    s32 found0;
    s32 unused;

    out = out_in;
    start = start_in;
    sceVu0CopyVector(&seg[0], start);
    sceVu0CopyVector(&seg[1], end);
    i = 0;
    handle = map_areas;
    found_p = found;
    hit_p = hits;
    dist_p = dist;
    do {
        if (*handle == 0 || !((area = **handle)->flags.b & 1)) {
            *found_p = 0;
        } else {
            min = 100000.0f;
            count = 0;
            j = 0;
            if (0 < area->entry_count) {
                do {
                    if (MapColl_CapsuleCast(area, &cur, seg, j, mask, first_hit)) {
                        Map_DistInline(&delta, start, cur.contact[0]);
                        if (delta.x < min) {
                            min = delta.x;
                            count++;
                            *hit_p = cur;
                        }
                    }
                    j++;
                } while (j < (area = **handle)->entry_count);
            }
            *found_p = count > 0;
            *dist_p = min;
        }
        i++;
        handle++;
        found_p++;
        hit_p++;
        dist_p++;
    } while (i < 2);
    found0 = found[0];
    if (found0 && found[1]) {
        nearest = hits;
        nearest = (dist[1] < dist[0]) ? &hits[1] : nearest;
        *out = *nearest;
    } else if (found0) {
        *out = hits[0];
    } else if (found[1]) {
        *out = hits[1];
    }
    return found0 != 0 || found[1] != 0;
}
