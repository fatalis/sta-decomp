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
            ActorList_SetCurrent(actor);
            Enemy_UpdateModelMatrix(actor);
            actor = ActorList_Next(&it1);
        } while (actor != NULL);
    }
    it2 = 0;
    focus = NULL;
    actor = ActorList_Next(&it2);
    if (actor != NULL) {
        do {
            ActorList_SetCurrent(actor);
            if (!Enemy_HasCameraFocus(actor) == 0) {
                EnemyScr_Event2018(actor);
                focus = actor;
                break;
            }
            actor = ActorList_Next(&it2);
        } while (actor != NULL);
    }
    if (focus != NULL) {
        Enemy_SetCameraFocused(1);
        busy = 1;
        Game_SetBusy(1);
        Camera_SetLookAt(Enemy_GetCameraTargetPtr(focus), 0.9f);
    } else if (Enemy_IsCameraFocused()) {
        busy = 0;
        Game_SetBusy(0);
        Enemy_SetCameraFocused(0);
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
            ActorList_SetCurrent(actor);
            if (!Actor_IsPlayer(actor)) {
                Enemy_UpdateDeath(actor, dt);
                Enemy_UpdateFadeIn(actor, dt);
                Enemy_UpdateLookBlend(actor, dt);
                Enemy_UpdateTimers(actor, dt);
                Enemy_UpdateFade(actor, dt);
                Enemy_UpdateAlpha(actor, dt);
                if (actor_tick_slot == idx % 8) {
                    Enemy_SetSightTick(actor, 1);
                } else {
                    Enemy_SetSightTick(actor, 0);
                }
                Enemy_SetOutOfRange(actor, Enemy_CheckOutOfRange(actor));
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
                ActorList_SetCurrent(actor);
                if (Actor_IsPlayer(actor) || actor == focus) {
                    Actor_UpdateTransform(actor, dt, 0);
                } else if (!Actor_IsPlayer(actor)) {
                    Mdl_CopyOtherFrame(actor->body->ctl.inst_handle);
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
                skip = (u8)Enemy_IsOutOfRange(p);
                ActorList_SetCurrent(p);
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
                ActorList_SetCurrent(actor);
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
                skip = (u8)Enemy_IsOutOfRange(actor);
                ActorList_SetCurrent(actor);
                Actor_UpdateCollision(actor, dt, skip);
                if ((u8)skip == 0) {
                    {
                        Actor *a = (Actor *)actor;

                        if (a->enemy.spawn_frames < 3) {
                            a->enemy.spawn_frames = a->enemy.spawn_frames + 1;
                        }
                    }
                }
                actor = ActorList_Next(&it7);
            } while (actor != NULL);
        }
    }
}

u8 actor_tick_slot;
