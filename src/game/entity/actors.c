#include "game/enemy.h"
#include "game/core.h"
#include "sdk/libvu0.h"
#include "game/entity.h"
#include "game/model.h"
#include "game/player.h"

void Actors_UpdateAll(f32 dt) {
    s32 it1;
    s32 it3;
    s32 it4;
    s32 it5;
    s32 it6;
    s32 it7;
    s32 it2;
    Actor *focus;
    u8 busy;
    Actor *actor;
    u8 idx;

    busy = Game_GetBusy();
    it1 = 0;
    actor = ActorList_Next(&it1);
    if (actor != NULL) {
        do {
            ActorList_SetCount(actor);
            Enemy_UpdateModelMatrix(actor);
            actor = ActorList_Next(&it1);
        } while (actor != NULL);
    }
    it2 = 0;
    focus = NULL;
    actor = ActorList_Next(&it2);
    if (actor != NULL) {
        do {
            ActorList_SetCount(actor);
            if (!Enemy_Get5B1b2(actor) == 0) {
                EnemyScr_Event2018(actor);
                focus = actor;
                break;
            }
            actor = ActorList_Next(&it2);
        } while (actor != NULL);
    }
    if (focus != NULL) {
        Enemy_SetGlobalFlagF1C(1);
        busy = 1;
        Game_SetBusy(1);
        Camera_SetPosition((s32)Enemy_Ptr700(focus), 0.9f);
    } else if (Enemy_GetGlobalFlagF1C()) {
        busy = 0;
        Game_SetBusy(0);
        Enemy_SetGlobalFlagF1C(0);
    }
    if (busy || (u64)Player_IsActionLocked()) {
        Enemy_SetAiDisabled(1);
    } else {
        Enemy_SetAiDisabled(0);
    }
    if (focus != NULL || (!busy && !(u64)Player_IsActionLocked())) {
        it3 = 0;
        idx = 0;
        actor = ActorList_Next(&it3);
        if (focus != NULL) {
            actor = focus;
        }
        while (actor != NULL) {
            ActorList_SetCount(actor);
            if (!Actor_IsPlayer(actor)) {
                Enemy_UpdateDeath(actor, dt);
                Enemy_UpdateTimer5C0(actor, dt);
                Enemy_UpdateBlend5CC(actor, dt);
                Enemy_UpdateTimers(actor, dt);
                Enemy_UpdateFade(actor, dt);
                Enemy_UpdateLerp(actor, dt);
                if (actor_tick_slot == idx % 8) {
                    Enemy_Set5B4b2(actor, 1);
                } else {
                    Enemy_Set5B4b2(actor, 0);
                }
                Enemy_Set5B6b5(actor, Enemy_CheckReachable(actor));
            }
            idx++;
            actor = ActorList_Next(&it3);
            if (focus != NULL) {
                break;
            }
        }
        actor_tick_slot++;
        if (actor_tick_slot >= 8) {
            actor_tick_slot = 0;
        }
    }
    if (busy || (u64)Player_IsActionLocked()) {
        it4 = 0;
        actor = ActorList_Next(&it4);
        if (actor != NULL) {
            do {
                ActorList_SetCount(actor);
                if (Actor_IsPlayer(actor) || actor == focus) {
                    Actor_UpdateTransform(actor, dt, 0);
                } else if (!Actor_IsPlayer(actor)) {
                    Mdl_ResetBones(actor->body->ctl.inst_handle);
                }
                actor = ActorList_Next(&it4);
            } while (actor != NULL);
        }
    } else {
        Actor *p;
        s32 skip;

        it5 = 0;
        p = ActorList_Next(&it5);
        if (p != NULL) {
            do {
                skip = (u8)Enemy_Get5B6b5(p);
                ActorList_SetCount(p);
                Actor_UpdateTransform(p, dt, skip);
                p = ActorList_Next(&it5);
            } while (p != NULL);
        }
    }
    if (busy || (u64)Player_IsActionLocked()) {
        it6 = 0;
        actor = ActorList_Next(&it6);
        if (actor != NULL) {
            do {
                ActorList_SetCount(actor);
                if (Actor_IsPlayer(actor) || actor == focus) {
                    Actor_UpdateCollision(actor, dt, 0);
                } else {
                    s8 *ctl = &actor->body->ctl;

                    if (!Actor_IsPlayer(actor)) {
                        sceVu0CopyVector((void *)(*(s32 *)(ctl + 0x18)), ctl + 0x40);
                        sceVu0CopyVector((void *)(*(s32 *)(ctl + 0x18) + 0x40), ctl + 0x50);
                    }
                }
                actor = ActorList_Next(&it6);
            } while (actor != NULL);
        }
    } else {
        s32 skip;

        it7 = 0;
        actor = ActorList_Next(&it7);
        if (actor != NULL) {
            do {
                skip = (u8)Enemy_Get5B6b5(actor);
                ActorList_SetCount(actor);
                Actor_UpdateCollision(actor, dt, skip);
                if ((u8)skip == 0) {
                    {
                        Actor *a = (Actor *)actor;

                        if (a->enemy.unk_3_0 < 3) {
                            a->enemy.unk_3_0 = a->enemy.unk_3_0 + 1;
                        }
                    }
                }
                actor = ActorList_Next(&it7);
            } while (actor != NULL);
        }
    }
}

u8 actor_tick_slot;
