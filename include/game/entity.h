/* Declarations src/game/entity/ owns (or that only it uses so far). */
#ifndef GAME_ENTITY_H
#define GAME_ENTITY_H

#include "common.h"

#include "actor.h"
#include "game/fx.h"
#include "game/collision_mesh.h"

extern u8 actor_bss_002704D0[];

void Actor_BuildRotMatrix(Actor *actor, Mtx *out);
void Actor_OffsetColliders(Actor *actor, Vec *offset);
void Actor_ProcessHitEvents(Actor *actor);
void Actor_UpdateAllVisibility(void);
s32 Enemy_TurnTowardTarget(Actor *actor, f32 rate);
void Proj_AttachToBone(FxParticle *fx, f32 dt);
void Proj_UpdateHoming(FxParticle *fx, f32 dt);
void Proj_Update(FxParticle *fx);
u8 Actor_CanTarget(FxInstance *fx, Actor *target);
s32 Actor_GetBoneWorldMatrix(Actor *actor, u8 idx, Mtx *out);
MdlBone *Actor_GetBone(Actor *actor, u32 idx_in);
void Actor_ResolveActorCollisionB(Actor *actor, f32 unused1);
void Actor_ResolveActorCollision(Actor *actor, f32 unused1);
void Actor_ResolveGround(Actor *actor, f32 unused1);
void Combat_ProcessHit(Actor *attacker, Attack *attack, Actor *target, s32 part);
void Combat_ProcessHitWrap(Actor *attacker, Attack *attack, Actor *target, s32 part);
void Actor_ResolveWallCollision(Actor *actor, f32 unused1);
void Actor_Translate(Actor *actor, Vec *delta);
void Actor_UpdateAttachedColliders(Actor *actor);
void Actor_UpdateBones(Actor *actor);
void Actor_UpdateTransform(Actor *actor, f32 dt, s32 skip);
s32 Combat_ApplyDamage(Actor *target, s32 part, Attack *attack, u8 attacker_type, s32 *out);
void Combat_ApplyHitEffect(
        Actor *actor, u8 mode_in, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d);
void Combat_DispatchAttack(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting);
void Combat_UpdateProjectile(f32 t, MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
void Combat_UpdateAttack(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
void Combat_UpdateAttackWrap(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
s32 Combat_CalcDamage(AttackDamage *hit, u16 *resist, s32 magic);
void Combat_ResolveHit(
        Actor *actor, u8 mode, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d);
s32 Combat_SumDamage(u16 *damage, u16 *resist);
f32 Combat_CalcHitAngle(Actor *actor, f32 *out_threshold, f32 *out_extent, f32 *out_dist);
u8 Enemy_UpdateMovement(Actor *actor);
void Enemy_ExecMoveCmd(Actor *actor, s32 cmd);
void Enemy_ExecMoveCmdInt(Actor *actor, s32 cmd);
void Actors_UpdateAll(f32 dt);
void Actor_GetYawPitch(void *actor, void *yaw_in, void *pitch_in);
void Actor_GetDirNormalized(Actor *actor, f32 *out);
void Actor_GetDir(void *actor, f32 *out);
void Proj_SpawnFromSource(FxInstance *fx, CollHit *hit, u32 id);
void Proj_SpawnAttack(FxInstance *fx, Actor *target, s32 part, u32 id);
s32 Proj_FindTarget(
        void *start_in, Vec *end_in, void *target_in, s32 *out_part, Vec *out_pos_in, f32 radius);
Actor *Proj_FindBestTarget(
        Vec *origin, Vec *dir, f32 max_dist, f32 cone, f32 weight_in, s32 unused);
Actor *Proj_FindNearestEnemy(Vec *pos, f32 max_dist);
Actor *Proj_FindEnemyInCone(Vec *pos, Vec *dir, s32 check_line_of_sight, f32 max_distance,
        f32 pitch_span, f32 yaw_span);
void Proj_AttachToBoneB(FxParticle *fx);
void Proj_ReleaseEffect(FxParticle *fx);
f32 Vec_Distance(Vec *a, Vec *b);
void Actor_UpdateCollision(Actor *actor, f32 dt, s32 skip);

extern u8 actor_tick_slot;
extern u8 combat_sdata_00201C48;
#endif
