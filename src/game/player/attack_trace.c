#include "game/effect.h"
#include "game/math.h"
#include "sdk/libvu0.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/player.h"
#include "game/collision.h"
#include "game/map.h"

s32 Actor_IsFlag1Clear(FxInstance *, Actor *, ActorPart *, ActorPartDef *);
static s32 Attack_TestActor(FxParticle *o, Actor *a, CollSegment *ray, AttackHit *out);
static u64 Attack_GetFlagB2(Actor *arg0);
static s32 Attack_IsActive(Actor *o);
static s32 Attack_IsNull(u16 *arg0);
static u8 Attack_GetHitMask(FxParticle *o);

static inline FxEmitter *ent(FxInstance **t, u16 *i) {
    return (*t)->emitters[*i];
}

static inline u8 mask(FxParticle *o) {
    u8 m = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        FxHitRule *c = Attack_GetParams(o) + i;

        if (c->flags) {
            m |= Attack_GetCollFlags(c);
        }
    }
    return m;
}

s32 Attack_TraceProjectile(FxParticle *o, f32 unused1) {
    s32 ret;
    CollSegment ray;
    CollHit best;
    Vec pos;
    CollHit h2;
    CollHit h1;
    AttackHit bres;
    Mtx m;
    Vec v160;
    AttackHit res;
    Rec20 seg;
    AttackHit r;
    FxEmitter *e;
    s32 i1;
    u8 m1;
    s32 r3;
    s32 i2;
    u16 *pi;
    FxInstance **pt;
    u8 m2;
    s32 h;
    f32 min;
    s32 idx;
    u8 fl;
    Actor *a;
    Actor *ba;

    pi = &o->node;
    pt = &o->inst;
    if (!ent(pt, pi)->b1) {
        return 0;
    }
    ret = 0;
    if (o->local) {
        Fx_GetWorldMatrix(o, &m);
        sceVu0CopyVector(&pos, &m.m[3]);
    } else {
        sceVu0CopyVector(&pos, &o->pos);
    }
    e = ent(pt, pi);
    Seg_Init(&ray, &o->prev_pos, &pos, (&e->mods[e->mod_count].x4 + e->x5)[1 + e->x6 * 3]);
    m1 = 0;
    for (i1 = 0; i1 < 4; i1++) {
        FxHitRule *c = Attack_GetParams(o) + i1;

        if (c->flags) {
            m1 |= Attack_GetCollFlags(c);
        }
    }
    r3 = Map_RaycastCapsule(&o->prev_pos, &pos, m1, 0, &h2);
    m2 = 0;
    for (i2 = 0; i2 < 4; i2++) {
        FxHitRule *c = Attack_GetParams(o) + i2;

        if (c->flags) {
            m2 |= Attack_GetCollFlags(c);
        }
    }
    h = Map_RaycastNearest(&ray, m2, 0, &h1);
    if (h && r3) {
        min = Vec_Distance(h1.contact[0], &o->prev_pos);
        best = *(min < Vec_Distance(h2.contact[0], &o->prev_pos) ? &h1 : &h2);
    } else if (r3) {
        best = h2;
    } else if (h) {
        best = h1;
    } else {
        best.group_counts = 0;
    }
    min = 5.0f;
    idx = -1;
    fl = Attack_GetHitMask((void *)o);
    ba = 0;
    for (a = ActorList_FirstActive(); a; a = ActorList_NextActive()) {
        if (Attack_IsNull((void *)a) && !(fl & 1)) {
            continue;
        }
        if (Attack_IsActive((void *)a) && !(fl & 2)) {
            continue;
        }
        if (Attack_GetFlagB2(a) && !(fl & 8)) {
            continue;
        }
        if (!Actor_CanTarget(o->inst, a)) {
            continue;
        }
        if (Enemy_IsBusy(a)) {
            continue;
        }
        Enemy_CopyPosition(a, &v160);
        sceVu0CopyVector(&seg.p, &v160);
        seg.p.y -= u2f(a->def->height);
        seg.p.w = u2f(a->def->radius);
        sceVu0CopyVector(&seg.d, &axis_y);
        seg.d.w = u2f(a->def->height);
        Seg_ClosestPoints((void *)(&res), (void *)(&ray), (void *)(&seg));
        if (res.s.hit) {
            s32 k;

            r.s.hit = 0;
            k = Attack_TestActor((void *)o, (void *)a, &ray, &r);
            if (k != -1 && r.s.a.w < min) {
                idx = k;
                ba = a;
                min = r.s.a.w;
                bres = r;
            }
        }
    }
    if (idx != -1) {
        if (best.group_counts && best.contact[0][3] < min) {
            if (Attack_Ricochet(o, &best)) {
                ret = 1;
            }
        } else {
            if (Attack_SpawnHitEffect(o, ba, (u8)idx, &bres, 2)) {
                ret = 1;
            }
        }
    } else if (best.group_counts) {
        if (Attack_Ricochet(o, &best)) {
            ret = 1;
        }
    }
    return ret;
}

static s32 Attack_TestActor(FxParticle *o, Actor *a, CollSegment *ray, AttackHit *out) {
    s32 ret;
    s32 i;
    f32 best;
    s8 *seg;
    ActorPartDef *ai;
    AttackHit r;

    best = 5.0f;
    ret = -1;
    out->s.hit = 0;
    for (i = 0; i < a->part_count; i++) {
        seg = (s8 *)&a->parts[i];
        ai = a->part_defs[i];
        if (!ai->hittable) {
            continue;
        }
        if (a->id != 0 && ai->kind == 1) {
            continue;
        }
        if (a->id != 0 && ai->kind == 2) {
            continue;
        }
        if (!Actor_IsFlag1Clear(o->inst, a, seg, ai)) {
            continue;
        }
        Seg_ClosestPoints((void *)(&r), (void *)(ray), (void *)(seg));
        if (r.s.hit == 0) {
            continue;
        }
        if (r.s.a.w < best) {
            ret = i;
            best = r.s.a.w;
            *out = r;
        }
    }
    return ret;
}

static u64 Attack_GetFlagB2(Actor *arg0) {
    return arg0->def->move.unk_1D.b2;
}

static s32 Attack_IsActive(Actor *o) {
    return o->id != 0 && !o->def->move.unk_1D.b2;
}

static s32 Attack_IsNull(u16 *arg0) {
    return *arg0 == 0;
}

static inline u8 bits(FxHitRule *e) {
    u8 m = 0;

    if (e->flags == 0) {
        return 0;
    }
    if (e->player) {
        m |= 1;
    }
    if (e->enemy_1) {
        m |= 2;
    }
    if (e->enemy_2) {
        m |= 4;
    }
    if (e->enemy_3) {
        m |= 8;
    }
    return m;
}

static u8 Attack_GetHitMask(FxParticle *o) {
    u8 r;
    s32 i;
    FxEmitter *t;
    FxHitRule *e;

    r = 0;
    t = o->inst->emitters[o->node];
    {
        s32 a = t->mod_count * 20;

        e = (FxHitRule *)(t->x6 * 12 + (t->x5 * 4 + (a + (s32)t)) + 0x108);
    }
    for (i = 0; i < 4; i++) {
        r |= bits(&e[i]);
    }
    return r;
}

u8 Attack_GetCollFlags(FxHitRule *a) {
    u8 r = 0;

    if (a->kind_1) {
        r |= 2;
    }
    if (a->kind_2) {
        r |= 4;
    }
    if (a->kind_3) {
        r |= 8;
    }
    if (a->kind_4) {
        r |= 0x10;
    }
    if (a->kind_5) {
        r |= 0x20;
    }
    if (a->kind_6) {
        r |= 0x40;
    }
    if (a->kind_7) {
        r |= 0x80;
    }
    return r;
}

FxHitRule *Attack_GetParams(FxParticle *a) {
    FxEmitter *t = a->inst->emitters[a->node];
    s32 x = t->mod_count * 0x14;

    return (FxHitRule *)(t->x6 * 0xC + (t->x5 * 4 + (x + (s32)t)) + 0x108);
}
