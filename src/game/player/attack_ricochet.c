#include "sdk/math.h"
#include "game/effect.h"
#include "game/player.h"

static inline FxEmitter *Attack_EmitterInline(FxInstance **inst, u16 *node) {
    return (*inst)->emitters[*node];
}

/* Same entry, fetched base first and updated in place: inside the loop retail
 * adds base + index (addu base,idx), outside it index + base. */
static inline FxEmitter *Attack_EmitterInlineB(FxInstance **inst, u16 *node) {
    FxEmitter *emitter = (FxEmitter *)*inst;

    emitter = *(FxEmitter **)((u8 *)emitter + (*node << 2) + 0x210);

    return emitter;
}

static inline FxHitRule *Attack_HitRulesInline(FxEmitter *emitter) {
    return (FxHitRule *)(emitter->x6 * 12 +
                         (emitter->x5 * 4 +
                                 (uptr)((u8 *)(sptr)(emitter->mod_count * 20) + (sptr)emitter)) +
                         0x108);
}

static inline FxEvent *Attack_EventsInline(FxEmitter *emitter) {
    return (FxEvent *)((emitter->b1 ? 4 : 0) * 16 +
                       (emitter->x6 * 12 +
                               (emitter->x5 * 4 + (uptr)((u8 *)(sptr)(emitter->mod_count * 20) +
                                                          (sptr)emitter))) +
                       0x108);
}

static inline void Attack_RunRuleEvents(
        FxParticle *o, CollHit *hit, FxInstance **inst, u16 *node, s32 id, s32 rule) {
    s32 j;
    FxEvent *ev;
    Mtx mtx;
    FxEmitter *emitter;
    sptr offset;

    /* The event address is accumulated in n (flag term first, shifted in
     * place): that is what loads f7 first and builds the 4 after the entry
     * load. The single-expression getE() gives the in-loop order instead. */
    emitter = Attack_EmitterInline(inst, node);
    offset = emitter->b1 ? 4 : 0;
    offset <<= 4;
    offset += emitter->x6 * 12 +
              (emitter->x5 * 4 + (uptr)((u8 *)(sptr)(emitter->mod_count * 20) + (sptr)emitter));
    ev = (FxEvent *)(offset + 0x108);
    for (j = 0; j < 4; j++, ev++) {
        if (ev->rule == rule) {
            Fx_GetWorldMatrix(o, &mtx);
            sceVu0CopyVector(&mtx.m[3], &hit->contact[0]);
            mtx.m[3].w = 1.0f;
            Attack_HandleSfxEvent(o, id, ev, &mtx, 0, hit, 0);
        }
    }
}

s32 Attack_Ricochet(FxParticle *o, CollHit *hit) {
    Vec push;
    Vec normal;
    Vec back;
    Vec reflected;
    Mtx mtx;
    s32 i;
    s32 stopped;
    FxHitRule *rule;
    s32 j;
    FxEvent *ev;
    u8 kinds;
    f32 bounce;
    f32 speed;
    FxInstance **inst;
    u16 *node;

    node = &o->node;
    inst = &o->inst;
    stopped = 0;
    rule = Attack_HitRulesInline(Attack_EmitterInline(inst, node));
    for (i = 0; i < 4; i++, rule++) {
        if (rule->flags == 0) {
            continue;
        }

        kinds = 0;
        if (rule->kind_1) {
            kinds |= 2;
        }

        if (rule->kind_2) {
            kinds |= 4;
        }

        if (rule->kind_3) {
            kinds |= 8;
        }

        if (rule->kind_4) {
            kinds |= 0x10;
        }

        if (rule->kind_5) {
            kinds |= 0x20;
        }

        if (rule->kind_6) {
            kinds |= 0x40;
        }

        if (rule->kind_7) {
            kinds |= 0x80;
        }

        if (!((1 << hit->vertex->kind) & kinds)) {
            continue;
        }

        ev = Attack_EventsInline(Attack_EmitterInlineB(inst, node));
        for (j = 0; j < 4; j++, ev++) {
            if (ev->rule == i) {
                Fx_GetWorldMatrix(o, &mtx);
                sceVu0CopyVector(&mtx.m[3], &hit->contact[0]);
                mtx.m[3].w = 1.0f;
                Attack_HandleSfxEvent(o, 4, ev, &mtx, 0, hit, 0);
            }
        }

        if (rule->chance != 0.0f) {
            if (!(rule->chance < 100.0f)) {
                stopped = 1;
            } else if (!(rule->chance <= 100.0f * (RAND16_UNIT * (f32)(u32)(u16)Rand_Next()))) {
                stopped = 1;
            }

            if (stopped) {
                break;
            }
        }

        if (0.0f < rule->bounce) {
            bounce = 0.01f * rule->bounce;
            sceVu0ScaleVector(&push, &hit->contact[1], hit->contact[1].w * (1.0f + bounce));
            push.w = 0.0f;
            sceVu0AddVector(&o->pos, &push, &o->pos);
            o->pos.w = 1.0f;
            speed = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
            sceVu0ScaleVector(&back, &o->vel, -1.0f);
            sceVu0Normalize(&back, &back);
            normal.x = hit->vertex->normal.x;
            normal.y = hit->vertex->normal.y;
            normal.z = hit->vertex->normal.z;
            normal.w = 0.0f;
            Vec_Reflect(&normal, &back, &reflected);
            sceVu0ScaleVector(&o->vel, &reflected, speed * bounce);
        }
    }

    if (stopped) {
        Attack_RunRuleEvents(o, hit, inst, node, 5, i);
    } else {
        Attack_RunRuleEvents(o, hit, inst, node, 6, i);
    }

    return stopped;
}
