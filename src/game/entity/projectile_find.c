#include "actor.h"
#include "sdk/libvu0.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

s32 Actor_IsFlag1Clear(FxInstance *, Actor *, ActorPart *, ActorPartDef *);

s32 Proj_FindTarget(
        void *start_in, Vec *end_in, void *target_in, s32 *out_part, Vec *out_pos_in, f32 radius) {
    s32 start = (s32)start_in;
    s32 end = (s32)end_in;
    Actor *target = (Actor *)target_in;
    f32 *out_pos = (f32 *)out_pos_in;
    s32 best_idx, i;
    u8 *part;
    u8 *part_def;
    CollSegment seg;
    CollClosestPoints best;
    Vec target_pos;
    CollClosestPoints cur;
    f32 best_dist;

    Seg_Init(&seg, start_in, end_in, radius);
    best_dist = 5.0f;
    best_idx = -1;
    if (Enemy_IsBusy(target) != 0) {
        return 0;
    }
    Enemy_CopyPosition(target, &target_pos);
    if (Coll_CylinderVsSegment(
                &seg, &target_pos, u2f(target->def->radius), u2f(target->def->height)) == 0) {
        *out_part = 0;
        return 0;
    }
    for (i = 0; i < target->part_count; i++) {
        part = &target->parts[i];
        part_def = ((u8 **)target)[i + 0x4B4 / 4];
        if (((ActorPartDef *)part_def)->hittable) {
            if (target->id != 0 && (part_def[0x2C] & 7) == 1) {
                continue;
            }
            if ((part_def[0x2C] & 7) == 2 && target->id != 0) {
                continue;
            }
            if (Actor_IsFlag1Clear(0, target, part, part_def) != 0) {
                Seg_ClosestPoints(&cur, &seg, part);
                if (cur.hit != 0 && cur.a.w < best_dist) {
                    best_dist = cur.a.w;
                    best_idx = i;
                    best = cur;
                }
            }
        }
    }
    if (best_idx != -1) {
        *out_part = best_idx;
        if (out_pos != 0) {
            sceVu0CopyVector(out_pos, &best);
            out_pos[3] = 1.0f;
        }
        return 1;
    }
    *out_part = 0;
    return 0;
}
