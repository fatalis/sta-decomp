#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/math.h"
#include "game/enemy.h"
#include "game/entity.h"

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
