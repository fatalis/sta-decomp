#include "game/collision.h"
#include "sdk/libvu0.h"

void Seg_ClosestPoints(CollClosestPoints *out, CollSegment *seg1, CollSegment *seg2) {
    Vec delta;
    Vec pt1;
    Vec pt2;
    Vec sep;
    Vec along1;
    Vec along2;
    Vec rel1;
    Vec along1b;
    Vec rel2;
    Vec along2b;
    f32 dir_dot, proj1, proj2, det, proj;
    f32 t1, t2;
    u8 flags;

    sceVu0SubVector(&delta, seg2->p, seg1->p);
    dir_dot = sceVu0InnerProduct(seg1->d, seg2->d);
    proj1 = sceVu0InnerProduct(&delta, seg1->d);
    proj2 = sceVu0InnerProduct(&delta, seg2->d);
    det = 1.0f - dir_dot * dir_dot;
    flags = 0;
    t1 = (proj1 - dir_dot * proj2) / det;
    t2 = (dir_dot * proj1 - proj2) / det;
    out->t1 = t1 / seg1->d[3];
    out->t2 = t2 / seg2->d[3];
    out->hit = 0;
    if (t1 < 0.0f) {
        flags |= 1;
        t1 = 0.0f;
    } else if (!(t1 <= seg1->d[3])) {
        flags |= 2;
        t1 = seg1->d[3];
    }
    if (t2 < 0.0f) {
        flags |= 4;
        t2 = 0.0f;
    } else if (!(t2 <= seg2->d[3])) {
        flags |= 8;
        t2 = seg2->d[3];
    }
    sceVu0ScaleVector(&along1, seg1->d, t1);
    sceVu0AddVector(&pt1, &along1, seg1->p);
    sceVu0ScaleVector(&along2, seg2->d, t2);
    sceVu0AddVector(&pt2, &along2, seg2->p);
    sceVu0SubVector(&sep, &pt2, &pt1);
    if (flags) {
        u32 f = flags;

        if (f & 0xC) {
            sceVu0SubVector(&rel1, &pt2, seg1->p);
            proj = sceVu0InnerProduct(&rel1, seg1->d);
            if (proj < 0.0f) {
                t1 = 0.0f;
            } else if (proj > seg1->d[3]) {
                t1 = seg1->d[3];
            } else {
                t1 = proj;
            }
            sceVu0ScaleVector(&along1b, seg1->d, t1);
            sceVu0AddVector(&pt1, &along1b, seg1->p);
        }
        if (f & 3) {
            sceVu0SubVector(&rel2, &pt1, seg2->p);
            proj = sceVu0InnerProduct(&rel2, seg2->d);
            if (proj < 0.0f) {
                t2 = 0.0f;
            } else if (proj > seg2->d[3]) {
                t2 = seg2->d[3];
            } else {
                t2 = proj;
            }
            sceVu0ScaleVector(&along2b, seg2->d, t2);
            sceVu0AddVector(&pt2, &along2b, seg2->p);
        }
        sceVu0SubVector(&sep, &pt2, &pt1);
    }
    sceVu0CopyVector(&out->separation, &sep);
    sceVu0CopyVector(&out->a, &pt1);
    sceVu0CopyVector(&out->b, &pt2);
    out->separation.w = 0.0f;
    out->a.w = t1 / seg1->d[3];
    out->b.w = t2 / seg2->d[3];
    proj = seg1->p[3] + seg2->p[3];
    if (sceVu0InnerProduct(&sep, &sep) <= proj * proj) {
        out->hit = 1;
    }
}
