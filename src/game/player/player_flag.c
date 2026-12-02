#include "common.h"
#include "actor.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

u64 Player_IsRunning(void) {
    return player_actor->body->ctl.running;
}

void Player_GetRightVector(f32 *v) {
    f32 yaw = player_actor->body->rot.y;

    yaw += 1.5707964f;
    v[0] = -sinf(yaw);
    v[1] = 0.0f;
    v[2] = -cosf(yaw);
}

void Player_GetForwardVector(Vec *v) {
    f32 yaw = player_actor->body->rot.y;

    v->x = -sinf(yaw);
    v->y = 0.0f;
    v->z = -cosf(yaw);
}

Vec *Player_GetRotationPtr(void) {
    return &player_actor->body->rot;
}

void Player_CopyRotation(Vec *v) {
    sceVu0CopyVector(v, &player_actor->body->rot);
}

Vec player_position;

Vec *Player_GetPosition(void) {
    Player_GetFootPos(&player_position);
    return &player_position;
}

void Player_CopyPosition(Vec *out) {
    Player_GetFootPos(out);
}

ActorBody *Player_GetBody(void) {
    return player_actor->body;
}

void Player_CopyVec(Vec *v) {
    sceVu0CopyVector(v, &player_actor->body->pos);
}
