#include "common.h"
#include "actor.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

u64 Player_GetFlag521b5(void) {
    return (u64)((s64)player_sbss_002022E4->body->ctl.unk_3A1.b << 0x3A) >> 0x3F;
}

void Player_GetRightVector(f32 *v) {
    f32 a = player_sbss_002022E4->body->rot.y;

    a += 1.5707964f;
    v[0] = -sinf(a);
    v[1] = 0.0f;
    v[2] = -cosf(a);
}

void Player_GetForwardVector(Vec *v) {
    f32 a = player_sbss_002022E4->body->rot.y;

    v->x = -sinf(a);
    v->y = 0.0f;
    v->z = -cosf(a);
}

Vec *Player_GetRotationPtr(void) {
    return &player_sbss_002022E4->body->rot;
}

void Player_CopyRotation(Vec *v) {
    sceVu0CopyVector(v, &player_sbss_002022E4->body->rot);
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */
Vec player_position;

Vec *Player_GetPosition(void) {
    Player_GetPos(&player_position);
    return &player_position;
}

void Player_CopyPosition(Vec *arg0) {
    Player_GetPos(arg0);
}

ActorBody *Player_GetBody(void) {
    return player_sbss_002022E4->body;
}

void Player_CopyVec(Vec *v) {
    sceVu0CopyVector(v, &player_sbss_002022E4->body->pos);
}
