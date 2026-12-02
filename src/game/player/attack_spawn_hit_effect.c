#include "game/fx.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/effect.h"
#include "game/player.h"

static inline u8 Attack_ActorMaskInline(FxHitRule *rule) {
    u8 mask = 0;

    if (rule->flags == 0) {
        return 0;
    }
    if (rule->player) {
        mask |= 1;
    }
    if (rule->enemy_1) {
        mask |= 2;
    }
    if (rule->enemy_2) {
        mask |= 4;
    }
    if (rule->enemy_3) {
        mask |= 8;
    }
    return mask;
}

s32 Attack_SpawnHitEffect(FxParticle *o, Actor *target, s32 part, AttackHit *hit, s32 mode) {
    FxHitRule *matched[4];
    Mtx mtx;
    Mtx mtx2;
    FxHitRule **rules;
    s32 result;
    FxEvent *ev;
    FxHitRule *rule;
    FxEmitter *emitter;
    s32 k;
    s32 j;
    s32 i;
    s32 any_hit;
    u8 kinds;
    s32 actor_mask;
    s32 offset;

    result = 0;
    emitter = ((FxEmitter **)(*(s8 **)((s32)o + 0x90) + 0x210))[*(u16 *)((s32)o + 0x94)];
    rule = (FxHitRule *)(emitter->x6 * 12 +
                         (emitter->x5 * 4 +
                                 ((s32)((u8 *)(emitter->mod_count * 20) + (s32)emitter))) +
                         0x108);
    any_hit = 0;
    actor_mask = 0;
    if (target->id == 0) {
        actor_mask |= 1;
    } else {
        actor_mask |= 6;
    }
    if (target->def->move.unk_1D.b2) {
        actor_mask |= 8;
    }
    rules = matched;
    for (i = 0; i < 4; i++, rule++) {
        kinds = Attack_ActorMaskInline(rule);
        rules[i] = 0;
        if (kinds & actor_mask) {
            result = 1;
            if (rule->unk_D_3 == 0) {
                if (mode == 2) {
                    rules[i] = rule;
                    any_hit = result;
                }
            } else {
                rules[i] = rule;
                any_hit = result;
            }
        }
    }
    if (!any_hit) {
        return result;
    }
    {
        s32 k2;
        FxEvent *ev2;
        FxHitRule **rule_it;
        s32 j2;
        FxEmitter *emitter2;

        rule_it = rules;
        for (j2 = 0; j2 < 4; j2++, rule_it++) {
            if (*rule_it) {
                emitter2 = (FxEmitter *)*(s8 **)((s32)o + 0x90);
                emitter2 = *(FxEmitter **)((s32)emitter2 + (*(u16 *)((s32)o + 0x94) << 2) + 0x210);
                ev2 = (FxEvent *)((emitter2->b1 ? 4 : 0) * 16 +
                                  (emitter2->x6 * 12 +
                                          (emitter2->x5 * 4 +
                                                  ((s32)((u8 *)(emitter2->mod_count * 20) +
                                                          (s32)emitter2)))) +
                                  0x108);
                Fx_GetWorldMatrix(o, &mtx);
                sceVu0CopyVector(&mtx.m[3], &hit->s.a);
                mtx.m[3].w = 1.0f;
                for (k2 = 0; k2 < 4; k2++, ev2++) {
                    if (ev2->rule == j2) {
                        Attack_HandleSfxEvent(o, 4, ev2, &mtx, target, 0, part);
                    }
                }
            }
        }
    }
    if (mode == 2) {
        result = 0;
        for (j = 0; j < 4; j++, rules++) {
            FxHitRule *chosen = *rules;

            if (!(chosen != 0) == 0) {
                if (chosen->chance == 0.0f) {
                    break;
                }
                /* One || expression: its short-circuit branch is what goes
                 * straight to the loop exit, and the second compare keeps
                 * its local `bc1t .+2`. Two statements (res = a; if (res)
                 * break; res = b;) send the second bc1t to the exit. */
                result = 100.0f <= chosen->chance ||
                         100.0f * (1.5259022e-05f * (f32)((u32)Rand_Next() & 0xFFFF)) <
                                 chosen->chance;
                break;
            }
        }
        emitter = ((FxEmitter **)(*(s8 **)((s32)o + 0x90) + 0x210))[*(u16 *)((s32)o + 0x94)];
        offset = emitter->b1 ? 4 : 0;
        offset <<= 4;
        offset += emitter->x6 * 12 +
                  (emitter->x5 * 4 + ((s32)((u8 *)(emitter->mod_count * 20) + (s32)emitter)));
        ev = (FxEvent *)(offset + 0x108);
        Fx_GetWorldMatrix(o, &mtx2);
        sceVu0CopyVector(&mtx2.m[3], &hit->s.a);
        mtx2.m[3].w = 1.0f;
        for (k = 0; k < 4; k++, ev++) {
            if (ev->rule == j) {
                Attack_HandleSfxEvent(o, (u8)(result ? 5 : 6), ev, &mtx2, target, 0, part);
            }
        }
    }
    return result;
}
