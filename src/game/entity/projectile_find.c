#include "actor.h"
#include "sdk/libvu0.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

s32 Actor_IsFlag1Clear(FxInstance *, Actor *, ActorPart *, ActorPartDef *);

s32 Proj_FindTarget(void *a0_in, Vec *a1_in, void *a2_in, s32 *a3, Vec *t0_in, f32 unused5) {
    s32 a0 = (s32)a0_in;
    s32 a1 = (s32)a1_in;
    Actor *a2 = (Actor *)a2_in;
    f32 *t0 = (f32 *)t0_in;
    s32 bi, i;
    u8 *rec;
    u8 *e;
    CollSegment seg;
    CollClosestPoints best;
    Vec buf1;
    CollClosestPoints cur;
    f32 d;

    Seg_Init(&seg, a0_in, a1_in, unused5);
    d = 5.0f;
    bi = -1;
    if (Enemy_IsBusy(a2) != 0) {
        return 0;
    }
    Enemy_CopyPosition(a2, &buf1);
    if (Coll_CylinderVsSegment(&seg, &buf1, u2f(a2->def->radius), u2f(a2->def->height)) == 0) {
        *a3 = 0;
        return 0;
    }
    for (i = 0; i < a2->part_count; i++) {
        rec = &a2->parts[i];
        e = ((u8 **)a2)[i + 0x4B4 / 4];
        if (((ActorPartDef *)e)->unk_2D.f.b5) {
            if (a2->id != 0 && (e[0x2C] & 7) == 1) {
                continue;
            }
            if ((e[0x2C] & 7) == 2 && a2->id != 0) {
                continue;
            }
            if (Actor_IsFlag1Clear(0, a2, rec, e) != 0) {
                Seg_ClosestPoints(&cur, &seg, rec);
                if (cur.hit != 0 && cur.a.w < d) {
                    d = cur.a.w;
                    bi = i;
                    best = cur;
                }
            }
        }
    }
    if (bi != -1) {
        *a3 = bi;
        if (t0 != 0) {
            sceVu0CopyVector(t0, &best);
            t0[3] = 1.0f;
        }
        return 1;
    }
    *a3 = 0;
    return 0;
}
