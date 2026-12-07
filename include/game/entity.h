#ifndef GAME_ENTITY_H
#define GAME_ENTITY_H

#include "actor.h"
#include "common.h"
#include "game/collision_mesh.h"
#include "game/fx.h"

extern u8 actor_tick_slot;
extern u8 combat_side_mode;
extern u8 script_enemy_vars[];

void Actor_BuildRotMatrix(Actor *actor, Mtx *out);
u8 Actor_CanTarget(FxInstance *fx, Actor *target);
MdlBone *Actor_GetBone(Actor *actor, u32 idx_in);
s32 Actor_GetBoneWorldMatrix(Actor *actor, u8 idx, Mtx *out);
void Actor_GetDir(void *actor, Vec *out);
void Actor_GetDirNormalized(Actor *actor, Vec *out);
void Actor_GetYawPitch(Actor *actor, f32 *yaw, f32 *pitch);
void Actor_OffsetColliders(Actor *actor, Vec *offset);
void Actor_ProcessHitEvents(Actor *actor);
void Actor_ResolveActorCollision(Actor *actor, f32 unused1);
void Actor_ResolveActorCollisionB(Actor *actor, f32 unused1);
void Actor_ResolveGround(Actor *actor, f32 unused1);
void Actor_ResolveWallCollision(Actor *actor, f32 unused1);
void Actor_Translate(Actor *actor, Vec *delta);
void Actor_UpdateAllVisibility(void);
void Actor_UpdateAttachedColliders(Actor *actor);
void Actor_UpdateBones(Actor *actor);
void Actor_UpdateCollision(Actor *actor, f32 dt, s32 skip);
void Actor_UpdateTransform(Actor *actor, f32 dt, s32 skip);
void Actors_UpdateAll(f32 dt);
s32 Combat_ApplyDamage(Actor *target, s32 part, Attack *attack, u8 attacker_type, s32 *out);
s32 Combat_CalcDamage(AttackDamage *hit, u16 *resist, s32 magic);
f32 Combat_CalcHitAngle(Actor *actor, f32 *out_threshold, f32 *out_extent, f32 *out_dist);

/* Combat_ChooseActionByMode's mode: which action chooser it runs; the script command
   EnemyCmd_ChooseActionByMode passes it. */
typedef enum CombatChooseMode {
    COMBAT_CHOOSE_SCORED = 0, /* Combat_ChooseAction: the scored choice against the player */
    COMBAT_CHOOSE_HOME = 1 /* Combat_ChooseHomeAction: by the distance from home */
} CombatChooseMode;

void Combat_ChooseActionByMode(
        Actor *actor, u8 mode, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d);
void Combat_ChooseHomeAction(
        Actor *actor, u8 mode_in, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d);
void Combat_DispatchAttack(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting);
void Combat_ProcessHit(Actor *attacker, Attack *attack, Actor *target, s32 part);
void Combat_ProcessHitWrap(Actor *attacker, Attack *attack, Actor *target, s32 part);
s32 Combat_SumDamage(u16 *damage, u16 *resist);
void Combat_UpdateAttack(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
void Combat_UpdateAttackWrap(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
void Combat_UpdateProjectile(f32 t, MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
void Enemy_ExecMoveCmd(Actor *actor, s32 cmd);
void Enemy_ExecMoveCmdInt(Actor *actor, s32 cmd);
s32 Enemy_TurnTowardTarget(Actor *actor, f32 rate);
u8 Enemy_UpdateMovement(Actor *actor);
void Proj_AttachToBone(FxParticle *fx, f32 dt);
Actor *Proj_FindBestTarget(
        Vec *origin, Vec *dir, f32 max_dist, f32 cone, f32 weight_in, s32 unused);
Actor *Proj_FindEnemyInCone(Vec *pos, Vec *dir, s32 check_line_of_sight, f32 max_distance,
        f32 pitch_span, f32 yaw_span);
Actor *Proj_FindNearestEnemy(Vec *pos, f32 max_dist);
s32 Proj_FindTarget(Vec *start, Vec *end, Actor *target, s32 *out_part, Vec *out_pos, f32 radius);
void Proj_InitAttachToBone(FxParticle *fx);
void Proj_InitHoming(FxParticle *fx);
void Proj_ReleaseEffect(FxParticle *fx);
void Proj_SpawnAttack(FxInstance *fx, Actor *target, s32 part, u32 id);
void Proj_SpawnFromSource(FxInstance *fx, CollHit *hit, u32 id);
void Proj_UpdateHoming(FxParticle *fx, f32 dt);
f32 Vec_Distance(Vec *a, Vec *b);
#endif
