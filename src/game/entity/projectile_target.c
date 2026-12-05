#include "game/effect.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/entity.h"
#include "game/enemy.h"
#include "game/enemy_id.h"

static inline Vec *Actor_PosOrOrigin(Actor *actor) {
    return actor ? &actor->body->m.m[3] : &vec_origin;
}

Actor *Proj_FindBestTarget(
        Vec *origin, Vec *dir, f32 max_dist, f32 cone, f32 weight_in, s32 unused) {
    s32 it;
    Vec delta;
    Actor *cur;
    Actor *best;
    f32 weight;
    f32 best_dist;
    f32 dist;
    f32 dot;
    f32 half_cone;

    weight = weight_in;
    best_dist = max_dist;
    it = 0;
    cur = ActorList_Next(&it);
    best = NULL;
    if (cur != NULL) {
        half_cone = 0.5f * cone;
        do {
            if (cur->id != 0 && !Enemy_IsBusy(cur)) {
                sceVu0SubVector(&delta, Actor_PosOrOrigin(cur), origin);
                delta.z = 0.0f;
                delta.w = 1.0f;
                dist = sqrtf(sceVu0InnerProduct(&delta, &delta));
                sceVu0Normalize(&delta, &delta);
                dot = sceVu0InnerProduct(dir, &delta);
                if (!(half_cone < fabsf(dot))) {
                    dist = dist * ((PI - weight * fabsf(dot)) / PI);
                    if (dist < best_dist) {
                        best_dist = dist;
                        best = cur;
                    }
                }
            }

            cur = ActorList_Next(&it);
        } while (cur != NULL);
    }

    return best;
}

Actor *Proj_FindNearestEnemy(Vec *pos, f32 max_dist) {
    s32 it;
    Actor *actor;
    Actor *best;
    f32 dist;

    it = 0;
    actor = ActorList_Next(&it);
    best = NULL;
    while (actor != NULL) {
        if (actor->id != 0 && Enemy_IsBusy(actor) == 0) {
            dist = Vec_Distance(actor ? &actor->body->m.m[3] : &vec_origin, pos);
            if (dist < max_dist) {
                max_dist = dist;
                best = actor;
            }
        }

        actor = ActorList_Next(&it);
    }

    return best;
}

static inline Actor *Proj_GetOwnerInline(FxParticle *fx) {
    Actor **owner = fx->inst->owner;

    return owner ? *owner : 0;
}

void Proj_AttachToBone(FxParticle *fx, f32 dt) {
    Vec v;
    Actor *owner;
    u8 bone = fx->params[0];

    owner = Proj_GetOwnerInline(fx);
    if (owner && Actor_GetBoneWorldMatrix(owner, bone, &fx->m)) {
        sceVu0CopyVector(&v, (Vec *)&fx->inst->nodes[fx->node].sample.v[0].x);
        v.w = 1.0f;
        sceVu0ApplyMatrix((Vec *)fx, &fx->m, &v);
        sceVu0CopyVector(&fx->m.m[3], &vec_origin);
    }
}

void Proj_InitAttachToBone(FxParticle *fx) {
    Vec v;
    u8 bone;
    Actor **owner_ref;
    Actor *owner;

    bone = fx->params[0];
    owner_ref = fx->inst->owner;
    owner = owner_ref ? *owner_ref : 0;
    if (owner && Actor_GetBoneWorldMatrix(owner, bone, &fx->m)) {
        sceVu0CopyVector(&v, &fx->inst->nodes[fx->node].sample.v[0]);
        v.w = 1.0f;
        sceVu0ApplyMatrix(&fx->pos, &fx->m, &v);
        sceVu0CopyVector(&fx->m.m[3], &vec_origin);
    }
}

void Proj_ReleaseEffect(FxParticle *fx) {
    FxProcState state;

    state.w = fx->state.w;
    if (state.child != NULL) {
        Sfx_RequestStop(state.child);
        fx->state.child = NULL;
    }
}

static inline s32 Proj_IsSub10(u16 sub) {
    return sub == 0x10;
}

static inline s32 Proj_IsSub10Or31(u16 sub) {
    return sub == 0x10 || sub == 0x31;
}

static inline s32 Proj_OwnerValid(FxParticle *fx) {
    Actor *owner;
    MdlBone *bone;
    u16 type;
    u16 sub;
    s32 bad_a, bad_b, bad_c;

    owner = Proj_GetOwnerInline(fx);
    if (owner == 0) {
        return 0;
    }

    bone = Actor_GetBone(owner, (u32)fx->param_vec.y);
    if (bone == 0 || bone->flags.detached) {
        return 0;
    }

    type = owner->id;
    sub = owner->enemy.motion;
    bad_a = 0;
    if (type == ENEMY_PARAFELM && (!Proj_IsSub10(sub)) != 0) {
        bad_a = 1;
    }

    bad_b = 0;
    if (type == ENEMY_NEMESIS && (!Proj_IsSub10Or31(sub)) != 0) {
        bad_b = 1;
    }

    bad_a += bad_b;
    bad_c = 0;
    if (type == ENEMY_GARE_PARAFELM && (!Proj_IsSub10(sub)) != 0) {
        bad_c = 1;
    }

    bad_a += bad_c;

    return !(bad_a != 0);
}

void Proj_UpdateHoming(FxParticle *fx, f32 dt) {
    f32 yaw;
    f32 pitch;
    /* volatile: retail keeps this local on the stack and reloads it at each use. */
    volatile f32 heading;
    s32 part_idx;
    FxProcState new_state;
    FxProcState cur_state;
    Vec offset;
    Mtx rot;
    Vec hit_pos;
    Vec ray_end;
    Vec beam_end;
    Mtx hit_mtx;
    s32 has_player;
    f32 wrap;
    f32 max_turn;
    Actor *target;
    FxInstance *sfx;
    s32 sfx_id;
    ActorPart *part;

    if (!Proj_OwnerValid(fx)) {
        fx->life = fx->b1 = 0;

        return;
    }

    Mtx_FromTransform(&fx->m, &Actor_GetBone(Proj_GetOwnerInline(fx), (u32)fx->param_vec.y)->m);
    sceVu0CopyVector((Vec *)fx, &fx->m.m[3]);
    sceVu0CopyVector(&fx->m.m[3], &vec_origin);
    sceVu0ApplyMatrix(&offset, &fx->m, (Vec *)&fx->inst->nodes[fx->node].sample.v[0].x);
    sceVu0AddVector(&fx->pos, &fx->pos, &offset);
    fx->pos.w = 1.0f;
    has_player = 0;
    if (player_actor != 0 && player_actor->body != 0) {
        has_player = 1;
    }

    Vec_GetYawPitchBetween((Vec *)fx, (Vec *)&fx->m.m[2],
            has_player ? &player_actor->body->ctl.pos : &vec_origin, &yaw, 0);
    heading = atan2f(fx->m.m[2].x, fx->m.m[2].z);
    yaw += heading;
    if (PI < fabsf(yaw - fx->work.y)) {
        if (yaw < fx->work.y) {
            wrap = TWO_PI;
        } else {
            wrap = -TWO_PI;
        }

        yaw += wrap;
    }

    yaw -= fx->work.y;
    max_turn = dt * (fx->param_vec.x ? DEG_TO_RAD * fx->param_vec.x : 0.0f);
    if (max_turn < fabsf(yaw)) {
        yaw = max_turn * (f32)(yaw < 0.0f ? -1 : 1);
    }

    fx->work.y = yaw = yaw + fx->work.y;
    fx->work.x += fx->params[0] * dt;
    pitch = atan2f(fx->work.x, 190.0f);
    sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(pitch));
    sceVu0RotMatrixY(&rot, &rot, WRAP(yaw));
    sceVu0CopyMatrix(&fx->m, &rot);
    sceVu0ScaleVector(&ray_end, &fx->m.m[1], 10000.0f);
    sceVu0AddVector(&ray_end, &ray_end, &fx->pos);
    if (Map_LineTest((Vec *)fx, &ray_end, 3, 6, 0, &hit_pos)) {
        pitch = Vec_Distance((Vec *)fx, &hit_pos);
    } else {
        pitch = -1.0f;
    }

    sceVu0ScaleVector(&beam_end, &fx->m.m[1], pitch);
    sceVu0AddVector(&beam_end, &beam_end, &fx->pos);
    target = player_actor;
    if (Proj_FindTarget(&fx->pos, &beam_end, target, &part_idx, 0, fx->param_vec.z)) {
        Proj_SpawnAttack(fx->inst, target, (u8)part_idx, 0x2B);
        fx->life = fx->b1 = 0;
        sfx_id = (s32)fx->params[3];
        if (sfx_id != 0) {
            sfx = Sfx_Spawn(sfx_id, 0, 1, 0);
            if (sfx != 0) {
                part = &target->parts[part_idx];
                sceVu0CopyMatrix(&hit_mtx, &mtx_identity);
                sceVu0CopyVector(&hit_mtx.m[3], &part->detach_pos);
                Sfx_SetTransform(sfx, target ? &target->body->m : &mtx_identity);
            }
        }
    }

    if (fx->state.w == 0) {
        new_state.child = Sfx_Spawn((s32)fx->params[2], 0, 0, 0);
        fx->state.w = new_state.w;
    }

    if (fx->state.w != 0) {
        cur_state.w = fx->state.w;
        Sfx_SetPosition(cur_state.child, &hit_pos);
    }

    fx->scale.y = Vec_Distance(&hit_pos, (Vec *)fx);
}

static inline Actor *Proj_GetOwnerPtr(FxParticle *fx) {
    Actor **owner_ref = fx->inst->owner;

    return owner_ref != 0 ? *owner_ref : 0;
}

static inline s32 Proj_OwnerValidB(FxParticle *fx) {
    Actor *owner;
    MdlBone *bone;
    u16 type;
    s32 bad_a;
    s32 bad_c;
    u16 sub;
    s32 bad_b;

    owner = Proj_GetOwnerPtr(fx);
    if (owner == 0) {
        return 0;
    }

    bone = Actor_GetBone(owner, (u32)fx->param_vec.y);
    if (bone == 0 || bone->flags.detached) {
        return 0;
    }

    type = owner->id;
    sub = owner->enemy.motion;
    bad_a = 0;
    if (type == ENEMY_PARAFELM && (!Proj_IsSub10(sub)) != 0) {
        bad_a = 1;
    }

    bad_b = 0;
    if (type == ENEMY_NEMESIS && (!Proj_IsSub10Or31(sub)) != 0) {
        bad_b = 1;
    }

    bad_a = bad_a + bad_b;
    bad_c = 0;
    if (type == ENEMY_GARE_PARAFELM) {
        if ((!Proj_IsSub10(sub)) != 0) {
            bad_c = 1;
        } else {
            /* kept for the match: removing the self-assignment changes the code */
            bad_c = bad_c;
        }
    }

    return !(bad_a + bad_c);
}

void Proj_InitHoming(FxParticle *fx) {
    /* volatile: retail keeps this local on the stack and reloads it at each use. */
    volatile f32 yaw;
    Mtx mtx;
    MdlBone *bone;

    if (!Proj_OwnerValidB(fx)) {
        fx->life = (f32)(u32)(fx->b1 = 0);

        return;
    }

    bone = Actor_GetBone(Proj_GetOwnerPtr(fx), (u32)fx->param_vec.y);
    fx->param_vec.w = 1.0f;
    fx->work.x = fx->params[1];
    fx->state.w = 0;
    Mtx_FromTransform(&mtx, &bone->m);
    fx->work.y = yaw = atan2f(mtx.m[2].x, mtx.m[2].z);
    Proj_UpdateHoming(fx, 0.0f);
}
