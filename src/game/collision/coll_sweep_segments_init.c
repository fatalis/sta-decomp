#include "game/collision.h"
#include "game/math.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

void Coll_SweepSegmentsInit(CollSweepHit *out, CollSegment *a_start, CollSegment *a_end,
        CollSegment *b_start, CollSegment *b_end) {
    out->hit = 0;
    {
        s32 hit;
        f32 best_time;
        CollSegmentPair a = { { a_start, a_end } };
        CollSegmentPair b = { { b_start, b_end } };
        CollClosestPoints end;
        CollClosestPoints start;
        Vec half_a;
        Vec half_b;
        Vec start_dir;
        Vec end_dir;
        f32 step;
        CollClosestPoints *end_result;

        hit = 0;
        Seg_ClosestPoints(&start, a.segments[0], b.segments[0]);
        if (start.hit) {
            sceVu0CopyVector(out->point, &vec_zero);
            sceVu0ScaleVector(&half_a, &start.a, 0.5f);
            sceVu0AddVector(out->point, &half_a, out->point);
            sceVu0ScaleVector(&half_b, &start.b, 0.5f);
            sceVu0AddVector(out->point, &half_b, out->point);
            sceVu0CopyVector(out->separation, &start.separation);
            out->t1 = 0.0f;
            out->t2 = 0.0f;
            out->hit = 2;
            return;
        }
        end_result = &end;
        Seg_ClosestPoints(end_result, a.segments[1], b.segments[1]);
        if (end_result->hit) {
            hit = 1;
        }
        while (hit == 0) {
            sceVu0Normalize(&start_dir, &start.separation);
            sceVu0Normalize(&end_dir, &end.separation);
            if (sceVu0InnerProduct(&start_dir, &end_dir) < 0.5f) {
                break;
            }
            return;
        }
        {
            CollClosestPair endpoints = { &start, end_result };

            step = 2.0f / (sqrtf(sceVu0InnerProduct(&start.separation, &start.separation)) +
                                  sqrtf(sceVu0InnerProduct(&end.separation, &end.separation)));
            if (!(step <= 1.0f)) {
                step = 0.1f;
            }
            best_time = 1.0f;
            coll_sweep_steps = 0;
            Coll_SweepRecursive(out, &a, &b, 0.0f, 1.0f, &endpoints, &hit, &best_time, step);
            if (hit) {
                out->hit = 1;
            }
        }
    }
}

s32 coll_sweep_steps;
