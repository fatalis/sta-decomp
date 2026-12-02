#include "game/map.h"
#include "actor.h"
#include "common.h"
#include "game/entity.h"
#include "game/mdl.h"
#include "game/enemy.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/model.h"

typedef void (*Cb)(Actor *, f32);

typedef struct {
    Vec *p;
} __attribute__((aligned(16))) PV;
void Enemy_Kill(Actor *, s32);
s32 Ent_GetTypeByte(Actor *);
u8 Enemy_IsAiDisabled(void);
u8 EnemyScr_Event2001(Actor *, s32);
void EnemyScr_Event200COnHit(Actor *, s32, u8);
s32 Enemy_GetCollider(Actor *, u8, Vec **, Vec **);
void Actor_Animate(Actor *actor, f32 dt) {
    ActorCtl *ctl;
    u32 i;
    ActorPartDef *part_def;
    ActorPart *part;
    ActorBody *body;
    Vec root_delta;
    void (*override)(Actor *, f32);

    body = actor->body;
    ctl = &body->ctl;
    if (*(u16 *)(*((s8 **)body->ctl.model) + 0x16) == 0) {
        return;
    }
    if (actor->enemy.unk_7_6) {
        dt = 0.0f;
    }
    override = *(void (**)(Actor *, f32))((s8 *)actor + 0x538);
    if (override != 0) {
        override(actor, dt);
        return;
    }
    EnemyScr_Event2012(actor, dt);
    Enemy_UpdateMotion(actor, dt);
    Mdl_AnimateAll(ctl->inst, ctl->inst->motion, ctl->inst->frame);
    for (i = 0; i < (u32)actor->part_count; i++) {
        part_def = Enemy_GetPartValue(actor, i);
        part = Enemy_GetPart(actor, i);
        {
            f32 blend = part->unk_150;
            s16 id;
            f32 frame;
            s32 motion_a;
            s32 motion_b;

            if (blend != 0.0f) {
                id = part->id;
                frame = part->unk_144;
                motion_a = part_def->bone;
                motion_b = part_def->unk_2B;
                if (blend == 1.0f) {
                    Mdl_AnimateBones(ctl->inst, id, motion_a, motion_b, frame);
                } else {
                    Mdl_BlendMotion(ctl->inst, id, (u8)motion_a, (u8)motion_b, frame, 1.0f - blend);
                }
            }
        }
    }
    sceVu0SubVector(&root_delta, &ctl->frame->bones[1].base.m[3], &ctl->body->prev_root_pos);
    sceVu0CopyVector(&ctl->body->prev_root_pos, &ctl->frame->bones[1].base.m[3]);
    sceVu0CopyMatrix(&ctl->frame->bones[1].base, ((s8 *)ctl->body) + 0x60);
    Actor_UpdateBones(actor);
    sceVu0ApplyMatrix(&ctl->root_motion, &ctl->orient.m[0], &root_delta);
    sceVu0AddVector(&ctl->pos, &ctl->pos, &ctl->root_motion);
}

#define FF(p, o) (*(f32 *)((s8 *)(p) + (o)))

void Actor_UpdatePhysics(Actor *actor, f32 dt) {
    s32 i;
    ActorCtl *ctl;
    u8 move_mode;
    f32 gravity_step;

    ctl = &actor->body->ctl;
    move_mode = Enemy_GetAirState(actor);
    gravity_step = 3920.0f * dt;
    ctl->velocity.y += gravity_step;
    if (move_mode == 0) {
        Vec v;

        sceVu0ScaleVector(&v, &ctl->velocity, dt);
        sceVu0AddVector(&ctl->pos, &v, &ctl->pos);
    } else if (move_mode == 1) {
        Vec v;

        sceVu0ScaleVector(&v, &ctl->velocity, dt);
        sceVu0AddVector(&ctl->pos, &v, &ctl->pos);
    } else if (move_mode == 2) {
        Vec v;

        ctl->velocity.y = 0.0f;
        sceVu0ScaleVector(&v, &ctl->velocity, dt);
        sceVu0AddVector(&ctl->pos, &v, &ctl->pos);
    } else {
        u8 height_mode = 0;
        f32 max_step = 2.0f;
        f32 dy = 0.0f;
        Vec *p;

        EnemyScr_Event2023(actor, &height_mode, &max_step, &dy);
        switch (height_mode) {
        case 0:
            dy += FF(actor, 0x644);
            dy += Enemy_GetMoveParams(actor)->unk_18;
            break;
        case 1:
            dy += FF(actor, 0x684);
            dy += Enemy_GetMoveParams(actor)->unk_18;
            break;
        case 2:
            dy += FF(actor, 0x664);
            dy += Enemy_GetMoveParams(actor)->unk_18;
            break;
        case 3:
            p = Enemy_GetAreaOffset(actor);
            if (p) {
                dy += p->y;
            }
            dy += Enemy_GetMoveParams(actor)->unk_18;
            break;
        case 4:
            p = Enemy_GetAreaOffset(actor);
            if (p) {
                dy += p->y;
            }
            break;
        }
        dy -= ctl->pos.y;
        max_step *= dt;
        if (!(dy <= max_step)) {
            dy = max_step;
        }
        if (dy < -max_step) {
            dy = -max_step;
        }
        ctl->pos.y += dy;
        ctl->velocity.y = 0.0f;
    }
    if (!(ctl->pos.y <= 20000.0f)) {
        ctl->pos.y = 20000.0f;
        ctl->velocity.y = 0.0f;
    }
    Enemy_SyncPosition(actor);
    if (!(Enemy_GetHeightAboveFloor(actor) <= 2000.0f) && !Actor_IsPlayer(actor)) {
        if (!Enemy_IsDead(actor)) {
            Enemy_AddHp(actor, -Enemy_GetMaxHp(actor) - 1);
            Enemy_Kill(actor, 0);
            EnemyScr_Event200COnHit(actor, 0, Enemy_GetHpPercent(actor));
        }
        Enemy_IsDying(actor);
        Enemy_SetDying(actor, 1);
    }
    for (i = 0; i < actor->detached_count; i++) {
        u8 part_id;
        ActorPart *part;
        u8 bone;
        ActorPartDef *p;
        Vec v;
        Mtx mtx;
        Mtx rot;
        Vec offset;

        part_id = actor->detached_parts[i];
        p = Enemy_GetPartValue(actor, part_id);
        part = Enemy_GetPart(actor, part_id);
        bone = p->bone;
        part->detach_velocity.y += gravity_step * 0.25f;
        sceVu0ScaleVector(&v, &part->detach_velocity, dt);
        sceVu0AddVector(&part->detach_pos, &v, &part->detach_pos);
        sceVu0CopyMatrix(&mtx, &mtx_identity);
        mtx.m[0].x = part->detach_scale.x;
        mtx.m[1].y = part->detach_scale.y;
        mtx.m[2].z = part->detach_scale.z;
        Quat_ToMatrixB(&rot, &part->detach_spin);
        sceVu0MulMatrix(&part->detach_rot, &part->detach_rot, &rot);
        sceVu0ApplyMatrix(&offset, &part->detach_rot, &part->unk_120);
        sceVu0MulMatrix(&mtx, &mtx, &part->detach_rot);
        sceVu0AddVector(&mtx.m[3], &part->detach_pos, &offset);
        sceVu0CopyMatrix(&ctl->frame->bones[bone + 1].detached_parent, &mtx);
        if (!(part->detach_pos.y - Enemy_GetPositionPtr(actor)->y <= 5000.0f)) {
            Enemy_HidePart(actor, part_id);
            part->detach_pos.y = 5000.0f + Enemy_GetPositionPtr(actor)->y;
        }
    }
}

void Actor_UpdateCollision(Actor *actor, f32 dt, s32 skip) {
    ActorCtl *ctl;
    Vec delta;

    ctl = &actor->body->ctl;
    if (!Actor_IsPlayer(actor) && skip) {
        return;
    }
    Enemy_SetFrameInvulnerable(actor, 0);
    Enemy_SetFrameUnhittable(actor, 0);
    if (actor->motion_event) {
        Mdl_RunMotionEvents(ctl->inst, ctl->inst->motion, ctl->inst->frame, ctl->inst->prev_frame,
                actor->motion_event);
    } else {
        Mdl_RunMotionEvents(ctl->inst, ctl->inst->motion, ctl->inst->frame, ctl->inst->prev_frame,
                Combat_DispatchAttack);
    }
    if (!Actor_IsPlayer(actor)) {
        Actor_OffsetColliders(actor, &ctl->root_motion);
        Actor_ResolveActorCollision(actor, dt);
    }
    if (!Actor_IsPlayer(actor) && (map_areas[0] || map_areas[1])) {
        if (actor->collide) {
            actor->collide(actor, dt);
        } else {
            Actor_ResolveWallCollision(actor, dt);
            Actor_ResolveGround(actor, dt);
        }
    }
    if (!skip) {
        if (actor->update) {
            actor->update(actor, dt);
        } else {
            Enemy_UpdateAI(actor, dt);
        }
    }
    if (Actor_IsPlayer(actor)) {
        sceVu0SubVector(&delta, &ctl->pos, &ctl->base->prev_pos);
        Actor_OffsetColliders(actor, &delta);
        Actor_ResolveActorCollisionB(actor, dt);
        sceVu0CopyVector(&delta, &ctl->pos);
        if (actor->collide) {
            actor->collide(actor, dt);
        }
        ctl->base->area = 0;
        if (ctl->ground_hit.group_counts) {
            Actor_ProcessHitEvents(actor);
        }
        if (actor->update_move) {
            actor->update_move(actor, dt);
        }
        sceVu0SubVector(&delta, &ctl->pos, &delta);
        Actor_OffsetColliders(actor, &delta);
    } else {
        ctl->base->area = 0;
        Actor_ProcessHitEvents(actor);
        if (actor->update_move) {
            actor->update_move(actor, dt);
        } else {
            Actor_UpdateAttachedColliders(actor);
        }
    }
    if (actor->animate) {
        if (Actor_IsPlayer(actor)) {
            Player_UpdateArmBones(actor);
        }
    } else {
        Enemy_UpdateSfxTransform(actor);
    }
    sceVu0CopyVector(ctl->body, &ctl->pos);
    sceVu0CopyVector(&ctl->body->velocity, &ctl->velocity);
}

void Actor_UpdateTransform(Actor *actor, f32 dt, s32 skip) {
    Mtx bone_mtx;
    PV end;
    PV start;
    Vec local;
    DrawCapsule capsule;
    Mtx part_mtx;
    DrawCapsule part_capsule;
    ActorCtl *ctl;
    u8 i;
    u8 count;
    ActorPartDef *part_def;
    u32 j;
    ActorPart *part;
    Vec *axis;

    ctl = &actor->body->ctl;
    if (!Actor_IsPlayer(actor) && skip) {
        return;
    }
    Actor_UpdatePhysics(actor, dt);
    if ((*((Rec18 **)ctl->model))->x16 == 0) {
        return;
    }
    Actor_Animate(actor, dt);
    count = Enemy_GetColliderCount(actor);
    for (i = 0; i < count; i++) {
        end.p = 0;
        start.p = 0;
        if ((u8)Enemy_GetCollider(actor, i, &end.p, &start.p)) {
            part_def = Enemy_GetPartValue(actor, actor->collider_parts[i]);
            sceVu0CopyMatrix(&bone_mtx, &ctl->frame->bones[part_def->bone + 1].m);
            sceVu0CopyVector(start.p, end.p);
            sceVu0CopyVector(&local, &part_def->unk_A0);
            local.w = 1.0f;
            sceVu0ApplyMatrix(end.p, &bone_mtx, &local);
            end.p->w = part_def->unk_A0.w * ctl->scale[1];
            start.p->w < 0.0f ? sceVu0CopyVector(start.p, end.p) : (void)0;
            if (game_settings.debug_lines && !Actor_IsPlayer(actor)) {
                sceVu0CopyMatrix(&capsule.m, &mtx_identity);
                capsule.col = 0x4000FF00;
                sceVu0CopyVector(&capsule.pos, start.p);
                sceVu0SubVector(&capsule.dir, end.p, start.p);
                capsule.dir.w = sqrtf(sceVu0InnerProduct(&capsule.dir, &capsule.dir));
                sceVu0Normalize(&capsule.dir, &capsule.dir);
                Draw_DebugCapsule(&capsule);
            }
        } else {
            if (end.p) {
                end.p->w = -100.0f;
            }
            if (start.p) {
                start.p->w = -100.0f;
            }
        }
    }
    for (j = 0; j < (u32)actor->part_count; j++) {
        part_def = Enemy_GetPartValue(actor, j);
        if (part_def->hittable) {
            sceVu0CopyVector(&ctl->parts[j].unk_20.m[0], &ctl->parts[j].unk_0);
            sceVu0CopyVector(&ctl->parts[j].unk_20.m[1], &ctl->parts[j].unk_10);
            part = &ctl->parts[j];
            axis = &part->unk_10;
            sceVu0CopyMatrix(&part_mtx, &ctl->frame->bones[part_def->bone + 1].m);
            sceVu0CopyVector(&part->unk_0, &part_def->unk_0);
            part->unk_0.w = 1.0f;
            sceVu0CopyVector(axis, &part_def->unk_10);
            axis->w = 1.0f;
            sceVu0ApplyMatrix(&part->unk_0, &part_mtx, &part->unk_0);
            sceVu0ApplyMatrix(axis, &part_mtx, axis);
            sceVu0SubVector(axis, axis, &part->unk_0);
            axis->w = 0.0f;
            dt = sqrtf(sceVu0InnerProduct(axis, axis));
            sceVu0Normalize(axis, axis);
            part->unk_0.w = part_def->unk_0.w * ctl->scale[1];
            axis->w = dt;
            if (game_settings.debug_lines && !Actor_IsPlayer(actor) &&
                    !(Enemy_GetPart(actor, j)->unk_160.b & 1) && j != ctl->body->body_part &&
                    j != ctl->body->base_part) {
                sceVu0CopyMatrix(&part_capsule.m, &mtx_identity);
                part_capsule.col = 0x40FFFFFF;
                sceVu0CopyVector(&part_capsule.pos, &part->unk_0);
                sceVu0CopyVector(&part_capsule.dir, axis);
                Draw_DebugCapsule(&part_capsule);
            }
        }
    }
}

void Combat_UpdateAttackWrap(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting) {
    Combat_UpdateAttack(inst, motion, bone, ev, params, starting);
}

void Actor_Translate(Actor *actor, Vec *delta) {
    f32 *ends[4];
    f32 *starts[4];
    u8 i;
    u8 count;

    sceVu0AddVector(&actor->enemy.goal_pos, &actor->enemy.goal_pos, delta);
    sceVu0AddVector(&actor->enemy.route_pos, &actor->enemy.route_pos, delta);
    sceVu0AddVector(&actor->enemy.home_pos, &actor->enemy.home_pos, delta);
    sceVu0AddVector(&actor->enemy.target_pos, &actor->enemy.target_pos, delta);
    count = Enemy_GetColliderCount(actor);
    for (i = 0; i < count; i++) {
        ends[0] = 0;
        starts[0] = 0;
        if ((u8)Enemy_GetCollider(actor, i, ends, starts)) {
            sceVu0AddVector(ends[0], ends[0], delta);
            sceVu0AddVector(starts[0], starts[0], delta);
        }
    }
}

void Combat_ProcessHitWrap(Actor *attacker, Attack *attack, Actor *target, s32 part) {
    Combat_ProcessHit(attacker, attack, target, part);
}

u8 Actor_IsFlag1Clear(FxInstance *inst, Actor *actor, ActorPart *part, ActorPartDef *def) {
    return !(part->unk_160.b & 1);
}

static inline u8 Combat_CanHit(Actor *attacker, Actor *target) {
    if (Actor_IsPlayer(attacker)) {
        if (Actor_IsPlayer(target)) {
            return 0;
        }
        return 1;
    }
    return EnemyScr_Event2001(attacker, Ent_GetTypeByte(target));
}

u8 Actor_CanTarget(FxInstance *fx, Actor *target) {
    u8 ok;
    Actor *owner;
    u8 can_hit;

    ok = 1;
    owner = (Actor *)Sfx_GetOwner(fx);
    if (owner && owner->spawned && owner->active) {
        if (Enemy_IsAiDisabled()) {
            can_hit = 0;
        } else {
            can_hit = Combat_CanHit(owner, target);
        }
        ok = can_hit;
    }
    return ok;
}

void Actor_UpdateAllVisibility(void) {
    s32 it = 0;
    Actor *actor;

    for (actor = ActorList_Next(&it); actor; actor = ActorList_Next(&it)) {
        Mdl_CopyOtherFrame(actor->body->ctl.inst_handle);
    }
}
