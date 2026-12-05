#include "game/enemy.h"
#include "game/entity.h"
#include "sdk/math.h"
#include "game/map.h"

/* Its result is used unmasked as s32; the definition returns u8, so no header has it. */
s32 Actor_IsPartIntact(FxInstance *, Actor *, ActorPart *, ActorPartDef *);

s32 Proj_FindTarget(Vec *start, Vec *end, Actor *target, s32 *out_part, Vec *out_pos, f32 radius) {
    s32 best_idx, i;
    ActorPart *part;
    ActorPartDef *part_def;
    CollSegment seg;
    CollClosestPoints best;
    Vec target_pos;
    CollClosestPoints cur;
    f32 best_dist;

    Seg_Init(&seg, start, end, radius);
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
        part_def = target->part_defs[i];
        if (part_def->hittable) {
            if (target->id != 0 && part_def->kind == ACTOR_PART_PLAYER) {
                continue;
            }

            if (part_def->kind == ACTOR_PART_BODY && target->id != 0) {
                continue;
            }

            if (Actor_IsPartIntact(0, target, part, part_def) != 0) {
                Seg_ClosestPoints(&cur, &seg, (CollSegment *)part);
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
            sceVu0CopyVector(out_pos, (Vec *)&best);
            out_pos->w = 1.0f;
        }

        return 1;
    }

    *out_part = 0;

    return 0;
}

Actor *Proj_FindEnemyInCone(Vec *pos, Vec *dir, s32 check_line_of_sight, f32 max_distance,
        f32 pitch_span, f32 yaw_span) {
    f32 yaw_error;
    f32 pitch_error;
    s32 iterator;
    Vec to_enemy;
    Vec dir_norm;
    Vec enemy_pos;
    Vec hit_pos;
    Actor *target;
    Actor *enemy;
    f32 pitch_limit;
    f32 yaw_limit;
    f32 range;
    f32 best_score;
    f32 distance;
    f32 score;
    s32 visible;

    range = max_distance;
    pitch_limit = (f32)pitch_span;
    yaw_limit = (f32)yaw_span;
    target = NULL;
    best_score = 65535.0f;
    iterator = 0;
    enemy = ActorList_Next(&iterator);
    sceVu0Normalize(&dir_norm, dir);
    if (enemy != NULL) {
        do {
            if (enemy->id != 0 && Enemy_IsBusy(enemy) == 0) {
                sceVu0CopyVector(&enemy_pos, Enemy_GetBodyPosPtr(enemy));
                distance = Vec_Distance(&enemy_pos, pos);
                if (!(range < distance)) {
                    sceVu0SubVector(&to_enemy, &enemy_pos, pos);
                    sceVu0Normalize(&to_enemy, &to_enemy);
                    Vec_GetYawPitchBetween(pos, dir, &enemy_pos, &yaw_error, &pitch_error);
                    yaw_error = fabsf(yaw_error);
                    pitch_error = fabsf(pitch_error);
                    if (!(0.5f * pitch_limit < pitch_error) && !(0.5f * yaw_limit < yaw_error)) {
                        score = (1.0f + pitch_error) * (distance * (1.0f + yaw_error));
                        if (score < 0.0f) {
                            score = -score;
                        }

                        if (score < best_score) {
                            if (check_line_of_sight != 0) {
                                visible = !Map_LineTest(pos, &enemy_pos, 3, 0x26, 0, &hit_pos);
                            } else {
                                visible = 1;
                            }

                            if (visible != 0) {
                                best_score = score;
                                target = enemy;
                            }
                        }
                    }
                }
            }

            enemy = ActorList_Next(&iterator);
        } while (enemy != NULL);
    }

    return target;
}
