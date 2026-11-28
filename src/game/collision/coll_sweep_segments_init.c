#include "game/collision.h"

extern Vec gZeroVec_003139A0;
extern s32 gCollSweepSegmentsInitSbss_00201F24;

f32 sceVu0InnerProduct(Vec *, Vec *);
void sceVu0Normalize(Vec *, Vec *);
void sceVu0AddVector(Vec *, Vec *, Vec *);
void sceVu0ScaleVector(Vec *, Vec *, f32);
void sceVu0CopyVector(Vec *, Vec *);
f32 sqrtf(f32);

void Coll_SweepSegmentsInit_1_00151E50(CollSweepHit *out, CollSegment *a0, CollSegment *a1,
                                      CollSegment *b0, CollSegment *b1) {
    out->hit = 0;
    {
        s32 hit;
        f32 bestTime;
        CollSegmentPair a = {{a0, a1}};
        CollSegmentPair b = {{b0, b1}};
        CollClosestPoints end;
        CollClosestPoints start;
        Vec halfA;
        Vec halfB;
        Vec startDirection;
        Vec endDirection;
        f32 step;
        CollClosestPoints *endResult;

        hit = 0;
        Seg_ClosestPoints_3_00151B20(&start, a.segments[0], b.segments[0]);
        if (start.hit) {
            sceVu0CopyVector(&out->point, &gZeroVec_003139A0);
            sceVu0ScaleVector(&halfA, &start.a, 0.5f);
            sceVu0AddVector(&out->point, &halfA, &out->point);
            sceVu0ScaleVector(&halfB, &start.b, 0.5f);
            sceVu0AddVector(&out->point, &halfB, &out->point);
            sceVu0CopyVector(&out->separation, &start.separation);
            out->t1 = 0.0f;
            out->t2 = 0.0f;
            out->hit = 2;
            return;
        }

        endResult = &end;
        Seg_ClosestPoints_3_00151B20(endResult, a.segments[1], b.segments[1]);
        if (endResult->hit) {
            hit = 1;
        }
        while (hit == 0) {
            sceVu0Normalize(&startDirection, &start.separation);
            sceVu0Normalize(&endDirection, &end.separation);
            if (sceVu0InnerProduct(&startDirection, &endDirection) < 0.5f) {
                break;
            }
            return;
        }
        {
            CollClosestPair endpoints = {&start, endResult};

            step = 2.0f / (sqrtf(sceVu0InnerProduct(&start.separation, &start.separation)) +
                           sqrtf(sceVu0InnerProduct(&end.separation, &end.separation)));
            if (!(step <= 1.0f)) {
                step = 0.1f;
            }
            bestTime = 1.0f;
            gCollSweepSegmentsInitSbss_00201F24 = 0;
            Coll_SweepRecursive_0_00150730(out, &a, &b, 0.0f, 1.0f, &endpoints, &hit, &bestTime, step);
            if (hit) {
                out->hit = 1;
            }
        }
    }
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sbss.c): gCollSweepSegmentsInitSbss_00201F24 */
s32 gCollSweepSegmentsInitSbss_00201F24;
#endif
