#include "game/enemy.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/map_object.h"
#include "game/sound.h"
#include "game/player.h"

static void Attack_ApplyHit(FxParticle *a0, FxEvent *a1, Actor *a2, CollHit *a3, s32 t0, u8 t1);
void Combat_ProcessHitWrap(s32, void *, Actor *, s32);

void Attack_HandleSfxEvent(
        FxParticle *a0, s32 id, FxEvent *e, Mtx *a3, Actor *t0, CollHit *t1, s32 t2) {
    Vec V;
    Mtx M2;
    s8 str[0x100];
    Mtx M1;
    s32 i;
    s32 name;
    s32 mode;
    FxInstance *h;

    if (e->id == id) {
        for (i = 0; i < 4; i++) {
            if (e->se[i].id != 0) {
                if (a0->local) {
                    Fx_GetWorldMatrix(a0, &M1);
                    sceVu0CopyVector(&V, &M1.m[3]);
                } else {
                    sceVu0CopyVector(&V, &a0->pos);
                }
                a0->sound = Snd_PlaySeAttached(e->se[i].id, e->se[i].volume, &a0->prev_pos.x);
            }
        }
        switch (e->kind) {
        case 0:
            break;
        case 1:
            name = e->args[0];
            mode = e->args[1];
            if (name != 0) {
                h = Sfx_Spawn(name, 0, 0, 0);
                if (h != 0) {
                    switch (mode) {
                    case 0:
                        Sfx_SetMatrixOrAim(h, a3);
                        break;
                    case 1:
                        Mtx_RotateToward(&M2, a3->m[2].x, a3->m[2].z);
                        sceVu0CopyVector(&M2.m[3], &a3->m[3]);
                        Sfx_SetMatrixOrAim(h, &M2);
                        break;
                    default:
                        sprintf(str, "abnormal sfxevent-parameter. in SFX(%d)\n", name);
                        break;
                    }
                    if (a0->inst->has_attack) {
                        Sfx_SetAttack(h, Sfx_GetAttack(a0->inst));
                    }
                    Sfx_SetOwner(h, (Actor *)Sfx_GetOwner(a0->inst));
                }
            }
            break;
        case 2:
            Attack_ApplyHit(a0, e, t0, t1, t2, 0);
            break;
        }
        if (e->kind != 2 && 0 < e->args[3]) {
            Attack_ApplyHit(a0, e, t0, t1, t2, 3);
        }
    }
}

static void Attack_ApplyHit(FxParticle *a0, FxEvent *a1, Actor *a2, CollHit *a3, s32 t0, u8 t1) {
    EnemyType *s;
    Attack *p;
    FxInstance *o;
    Attack buf;

    o = a0->inst;
    if (o->has_attack) {
        p = &o->attack;
    } else {
        s = EnemyType_Get(a1->args[t1]);
        memset(&buf, 0, 0x40);
        p = &buf;
        buf.hit.head = s->hit.head;
        buf.hit.tail = s->hit.tail;
        buf.flags = s->flags;
        buf.magic = 1;
    }
    if (a2 != 0) {
        Combat_ProcessHitWrap(Sfx_GetOwner(o), p, a2, t0);
    } else if (a3 != 0) {
        MapObj_Hit((u16 *)p, a3);
    }
}

/* .rodata */
