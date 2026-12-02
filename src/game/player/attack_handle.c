#include "game/enemy.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/map_object.h"
#include "game/sound.h"
#include "game/player.h"

static void Attack_ApplyHit(
        FxParticle *o, FxEvent *e, Actor *target, CollHit *hit, s32 part, u8 arg_idx);
void Combat_ProcessHitWrap(s32, void *, Actor *, s32);

void Attack_HandleSfxEvent(
        FxParticle *o, s32 id, FxEvent *e, Mtx *m, Actor *target, CollHit *hit, s32 part) {
    Vec pos;
    Mtx aimed;
    s8 msg[0x100];
    Mtx world;
    s32 i;
    s32 sfx_id;
    s32 mode;
    FxInstance *sfx;

    if (e->id == id) {
        for (i = 0; i < 4; i++) {
            if (e->se[i].id != 0) {
                if (o->local) {
                    Fx_GetWorldMatrix(o, &world);
                    sceVu0CopyVector(&pos, &world.m[3]);
                } else {
                    sceVu0CopyVector(&pos, &o->pos);
                }
                o->sound = Snd_PlaySeAttached(e->se[i].id, e->se[i].volume, &o->prev_pos.x);
            }
        }
        switch (e->kind) {
        case 0:
            break;
        case 1:
            sfx_id = e->args[0];
            mode = e->args[1];
            if (sfx_id != 0) {
                sfx = Sfx_Spawn(sfx_id, 0, 0, 0);
                if (sfx != 0) {
                    switch (mode) {
                    case 0:
                        Sfx_SetMatrixOrAim(sfx, m);
                        break;
                    case 1:
                        Mtx_RotateToward(&aimed, m->m[2].x, m->m[2].z);
                        sceVu0CopyVector(&aimed.m[3], &m->m[3]);
                        Sfx_SetMatrixOrAim(sfx, &aimed);
                        break;
                    default:
                        sprintf(msg, "abnormal sfxevent-parameter. in SFX(%d)\n", sfx_id);
                        break;
                    }
                    if (o->inst->has_attack) {
                        Sfx_SetAttack(sfx, Sfx_GetAttack(o->inst));
                    }
                    Sfx_SetOwner(sfx, (Actor *)Sfx_GetOwner(o->inst));
                }
            }
            break;
        case 2:
            Attack_ApplyHit(o, e, target, hit, part, 0);
            break;
        }
        if (e->kind != 2 && 0 < e->args[3]) {
            Attack_ApplyHit(o, e, target, hit, part, 3);
        }
    }
}

static void Attack_ApplyHit(
        FxParticle *o, FxEvent *e, Actor *target, CollHit *hit, s32 part, u8 arg_idx) {
    EnemyType *type;
    Attack *attack;
    FxInstance *inst;
    Attack local_attack;

    inst = o->inst;
    if (inst->has_attack) {
        attack = &inst->attack;
    } else {
        type = EnemyType_Get(e->args[arg_idx]);
        memset(&local_attack, 0, 0x40);
        attack = &local_attack;
        local_attack.hit.head = type->hit.head;
        local_attack.hit.tail = type->hit.tail;
        local_attack.flags = type->flags;
        local_attack.magic = 1;
    }
    if (target != 0) {
        Combat_ProcessHitWrap(Sfx_GetOwner(inst), attack, target, part);
    } else if (hit != 0) {
        MapObj_Hit((u16 *)attack, hit);
    }
}
