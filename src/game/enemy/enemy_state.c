#include "game/enemy.h"
#include "game/gfx.h"
#include "game/ui.h"
#include "game/player.h"

void EnemyScr_Event200E(Actor *, u8);

s32 Enemy_GetSpawnId(Actor *actor) {
    MapObjArea **area;
    u16 idx;
    MapSpawn *spawn_rec;

    if (actor->own_ids) {
        return (actor->spawn_id % 100) & 0xFF;
    }
    area = actor->area;
    idx = actor->spawn_index;
    spawn_rec = area != NULL ? &(*area)->spawns[idx] : NULL;
    if (spawn_rec != NULL) {
        return (spawn_rec->id % 100) & 0xFF;
    }
    return (actor->spawn_id % 100) & 0xFF;
}

s32 Enemy_GetAreaId(Actor *actor) {
    s32 area_id;

    if (actor->own_ids) {
        area_id = actor->area_id;
    } else if (actor->area) {
        area_id = (*actor->area)->id;
    } else {
        area_id = 0;
    }
    return area_id;
}

s32 Actor_IsPlayer(Actor *actor) {
    return actor->id == 0;
}

s32 Enemy_IsBusy(Actor *actor) {
    u8 busy = 0;

    busy |= actor->body->ctl.base->dead;
    busy |= actor->unk_5A1_5;
    busy |= actor->enemy.frame_unhittable;
    return busy;
}

void Enemy_SetUnk5A1Bit5(Actor *actor, u8 value) {
    actor->unk_5A1_5 = value;
}

void Enemy_SetLookBlendRising(Actor *actor, u8 value) {
    actor->body->ctl.base->look_blend_rising = value;
}

s32 Enemy_IsDead(Actor *actor) {
    return actor->body->ctl.base->dead;
}

s32 Enemy_GetHitsLanded(Actor *actor) {
    return actor->enemy.hits_landed;
}

void Enemy_CountHitLanded(Actor *actor) {
    actor->enemy.hits_landed++;
    if (actor->enemy.hits_landed > 0x80) {
        actor->enemy.hits_landed = 0x80;
    }
}

s32 Enemy_GetHitsTaken(Actor *actor) {
    return actor->enemy.hits_taken;
}

void Enemy_CountHitTaken(Actor *actor) {
    actor->enemy.hits_taken++;
    if (actor->enemy.hits_taken > 0x80) {
        actor->enemy.hits_taken = 0x80;
    }
}

void Enemy_Kill(Actor *actor, s32 cause) {
    if (!actor->body->ctl.base->dead) {
        actor->body->ctl.base->dead = 1;
        EnemyScr_Event2017OnDeath(actor, cause);
        if (actor->body->ctl.base->dead) {
            if (!actor->enemy.no_drops) {
                Enemy_DropItems(actor);
            }
            if (!actor->enemy.no_reward) {
                Player_AddBaseStats(actor->def->reward.stats);
            }
        }
    }
}

f32 *Enemy_GetBoneMatrix(Actor *actor, u8 idx) {
    MdlInst *inst = *actor->body->inst;
    MdlFrame *cur =
            (MdlFrame *)((s32)inst->data + gs_dbuff_index * (inst->bone_count * 0x140 + 0x200));
    MdlFrame *other =
            (MdlFrame *)((s32)inst->data + !gs_dbuff_index * (inst->bone_count * 0x140 + 0x200));

    return &other->bones[(cur->bones + 1)[actor->part_defs[idx]->bone].parent].m.m[3].x;
}

void Enemy_HidePartWrap(Actor *actor, u8 idx) {
    Enemy_HidePart(actor, idx);
}

static inline void Enemy_ClampPartValueInline(ActorPart *part, s32 sub, s32 max) {
    part->value = clamp(part->value - sub, max);
}

void Enemy_UpdatePartStat(Actor *actor, u8 idx) {
    ActorPart *part;
    s32 max;
    s32 value;
    s32 max_b;
    s32 idx_b;

    idx_b = idx;
    part = &actor->parts[idx];
    part->unk_160.f.b0 = 0;
    part->unk_160.f.b2 = 0;
    max = actor->part_defs[idx]->max_value;
    Enemy_ClampPartValueInline(&actor->parts[idx], max, max);
    part = &actor->parts[idx_b];
    max_b = actor->part_defs[idx]->max_value;
    value = part->value + ((u32)(u16)max >> 1);
    if (value < 0) {
        value = 0;
    }
    if (max_b < value) {
        value = max_b;
    }
    part->value = value;
}

void Enemy_InitPart(Actor *actor, u8 idx) {
    Enemy_ReattachPart(actor, idx);
    Enemy_ShowPart(actor, idx);
    Enemy_UpdatePartStat(actor, actor->bone_hp_parts[actor->part_defs[idx]->bone]);
}

/* Enemy_DrainPartIdxInline passes the limit twice through a 3-parameter inline: that keeps
   CodeWarrior from sharing the part-def load with part_def_ref. */

static inline void Enemy_DrainPartInline(ActorPart *part, s32 max) {
    part->value = clamp(part->value - max, max);
}

static inline void Enemy_DrainPartDefInline(ActorPart *part, Actor *actor, u8 idx) {
    part->value =
            clamp(part->value - actor->part_defs[idx]->max_value, actor->part_defs[idx]->max_value);
}

static inline void Enemy_DrainPartIdxInline(Actor *actor, u8 idx) {
    Enemy_ClampPartValueInline(
            &actor->parts[idx], actor->part_defs[idx]->max_value, actor->part_defs[idx]->max_value);
}

void Enemy_BreakPart(Actor *actor, u8 hit_part, s32 flag) {
    u8 hp_part;
    ActorPartDef *part_def;
    ActorPartDef **part_def_ref;
    ActorPart *part;
    u8 i;
    MdlBone *bones;
    MdlBone *bone;
    u8 child_part, parent_part;
    s32 unused;
    s32 loss;
    s32 *hp_ptr;
    MdlInst *inst;
    MdlFrame *cur_frame;
    MdlFrame *other_frame;

    hp_part = actor->bone_hp_parts[actor->part_defs[hit_part]->bone];
    part_def = actor->part_defs[hp_part];
    part_def_ref = &actor->part_defs[hp_part];
    part = &actor->parts[hp_part];
    actor->enemy.revealed = 1;
    part->unk_160.f.b0 = 1;
    part->unk_160.f.b2 = 1;
    bones = actor->body->ctl.frame->bones;
    for (i = 1; i < (u32)actor->unk_78 + 1; i++) {
        bone = &bones[i];
        child_part = actor->bone_parts[bone->index];
        parent_part = actor->bone_parts[bones[bone->parent].index];
        if (parent_part != 0xFF && child_part != 0xFF && actor->parts[parent_part].unk_160.f.b0) {
            part = &actor->parts[child_part];
            part->unk_160.f.b0 = 1;
            part->unk_160.f.b2 = 1;
            Enemy_DrainPartInline(
                    &actor->parts[child_part], actor->part_defs[child_part]->max_value);
        }
    }
    if (flag) {
        Enemy_DrainPartIdxInline(actor, hp_part);
        loss = -(*part_def_ref)->max_value;
        hp_ptr = &actor->body->hp;
        {
            s32 hp = (u16)*hp_ptr + loss;
            s32 max_hp = actor->def->max_hp;

            if (hp < 0) {
                hp = 0;
            }
            if (max_hp < hp) {
                hp = max_hp;
            }
            *hp_ptr = (u16)hp;
        }
        actor->enemy.hp_change = loss;
        Enemy_HidePart(actor, hp_part);
        if ((*part_def_ref)->switches_motion_set) {
            actor->enemy.motion_set = 1;
            EnemyScr_Event2010(actor);
        }
    } else {
        inst = *actor->body->inst;
        cur_frame =
                (MdlFrame *)((s32)inst->data + gs_dbuff_index * (inst->bone_count * 0x140 + 0x200));
        other_frame = (MdlFrame *)((s32)inst->data +
                                   !gs_dbuff_index * (inst->bone_count * 0x140 + 0x200));
        Hud_AddHitMarker(
                &other_frame->bones[(cur_frame->bones + 1)[(*part_def_ref)->bone].parent].m.m[3].x,
                actor->enemy.hit_marker);
        if (part_def->scatters) {
            Enemy_ScatterPart(actor, hp_part);
        } else {
            Enemy_HidePart(actor, hp_part);
        }
    }
    EnemyScr_Event200E(actor, hp_part);
}
