#include "game/map.h"
#include "game/vu0.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"

static inline void vdist(Vec *out, Vec *a, Vec *b) {
    VU0_DIST(out, a, b);
}

s32 Map_RaycastSegment(Vec *a_, Vec *b, u8 m, s32 n, CollHit *out_) {
    f32 best[2];
    s32 ok[2];
    CollHit hit[2];
    Vec ray[2];
    CollHit res;
    Vec dv;
    CollHit *out;
    s32 i;
    Vec *a;
    s32 j;
    s32 cnt;
    MapObjArea ***q;
    s32 *okp;
    CollHit *hp;
    f32 *bp;
    f32 min;
    CollHit *p;
    MapObjArea *o;
    s32 o0;
    s32 r;

    out = out_;
    a = a_;
    sceVu0CopyVector(&ray[0], a);
    sceVu0CopyVector(&ray[1], b);
    i = 0;
    q = map_areas;
    okp = ok;
    hp = hit;
    bp = best;
    do {
        if (*q == 0 || !((o = **q)->flags.b & 1)) {
            *okp = 0;
        } else {
            min = 100000.0f;
            cnt = 0;
            j = 0;
            if (0 < o->entry_count) {
                do {
                    if (MapColl_CapsuleCast(o, &res, ray, j, m, n)) {
                        vdist(&dv, a, &res.contact[0]);
                        if (dv.x < min) {
                            min = dv.x;
                            cnt++;
                            *hp = res;
                        }
                    }
                    j++;
                } while (j < (o = **q)->entry_count);
            }
            *okp = cnt > 0;
            *bp = min;
        }
        i++;
        q++;
        okp++;
        hp++;
        bp++;
    } while (i < 2);
    o0 = ok[0];
    if (o0 && ok[1]) {
        p = hit;
        p = (best[1] < best[0]) ? &hit[1] : p;
        *out = *p;
    } else if (o0) {
        *out = hit[0];
    } else if (ok[1]) {
        *out = hit[1];
    }
    return o0 != 0 || ok[1] != 0;
}
