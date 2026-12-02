#include "game/effect.h"
#include "game/map_object.h"
#include "game/data.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/fx.h"

FxProcFlags fx_proc_flags_001F1E60[0x20] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 3 }, { 3 }, { 0 }, { 0 }, { 0 }, { 0 } };

FxProc fx_proc_table_001F1EA0[29] = { { FxProc_InitAtOrigin, FxProc_NopC, FxProc_NopA },
    { FxProc_InitAtOrigin, FxProc_NopB, FxProc_NopA },
    { FxProc_InitSeekCone, FxProc_SeekEnemyInCone, FxProc_NopA },
    { FxProc_InitTowardEnemy, FxProc_MoveToward, FxProc_NopA },
    { FxProc_AimAtBestTarget, FxProc_NopC, FxProc_NopA },
    { FxProc_SlideOnSurface, FxProc_StopAtWall, FxProc_NopA },
    { FxProc_AimAtEnemyCone, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomJitter, FxProc_NopC, FxProc_NopA },
    { FxProc_SetDone, FxProc_ScaleByDistance, FxProc_NopA },
    { FxProc_RandomWander, FxProc_NopC, FxProc_NopA },
    { FxProc_AttachRotatedB, FxProc_AttachRotated, FxProc_NopA },
    { FxProc_SnapToGround, FxProc_SpawnTimed, FxProc_NopA },
    { FxProc_TrackEnemyBone, FxProc_PullTowardEnemy, FxProc_NopA },
    { FxProc_InitHoming, FxProc_HomingProjectile, FxProc_ReleaseChild },
    { FxProc_AimAlongGround, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomRingPos, FxProc_NopC, FxProc_NopA },
    { FxProc_SeekNearestEnemy, FxProc_FollowPlayer, FxProc_NopA },
    { FxProc_InitLight, FxProc_UpdateLight, FxProc_StopLight },
    { FxProc_InitAtOrigin, FxProc_SplashDamage, FxProc_NopA },
    { FxProc_ScatterAround, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomBounce, FxProc_DropToGround, FxProc_NopA },
    { FxProc_InitAreaDamage, FxProc_AreaDamageWrap, FxProc_NopA },
    { FxProc_InitAtOrigin, FxProc_FireAtTarget, FxProc_NopA },
    { FxProc_InitChase, FxProc_ChaseEnemy, FxProc_NopA },
    { FxProc_InitAtOrigin, FxProc_SpawnRandomChild, FxProc_NopA },
    { FxProc_FollowEnemy, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomSpin, FxProc_OrientToVelocity, FxProc_NopA },
    { Proj_Update, Proj_UpdateHoming, Proj_ReleaseEffect },
    { Proj_AttachToBoneB, Proj_AttachToBone, FxProc_NopA } };

Vec D_001F2000 = { 0.0f, 980.0f };

void FxProc_OrientToVelocity(FxParticle *o, f32 dt) {
    Vec A;
    Vec D;
    Vec C;
    Vec B;
    Vec E;
    Mtx M;
    f32 spd;
    f32 rx;
    f32 d;
    f32 l;
    f32 s;
    f32 ry;
    f32 kB0;
    f32 rz;
    f32 a;
    f32 t;
    f32 y;
    f32 kE;
    f32 kD;

    spd = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
    kE = 0.0125663718f * *(volatile f32 *)&o->unk_B0.z;
    kD = 18.849556f * *(volatile f32 *)&o->unk_B0.y;
    kB0 = o->unk_B0.x;
    sceVu0Normalize(&A, &o->vel);
    B = D_001F2000;
    sceVu0ScaleVector(&C, &B, dt);
    l = spd + sqrtf(sceVu0InnerProduct(&C, &C));
    d = sceVu0InnerProduct(&A, &o->m.m[1]);
    s = (0.0f < d) ? 1.0f : -1.0f;
    sceVu0ScaleVector(&D, &o->m.m[1], -1.0f * s * (kB0 * (l * fabsf(d))));
    l = spd + sqrtf(sceVu0InnerProduct(&C, &C));
    d = sceVu0InnerProduct(&A, &o->m.m[2]);
    s = (0.0f < d) ? 1.0f : -1.0f;
    ry = s * (l * kE);
    d = sceVu0InnerProduct(&matrix_from_data_001F2140, &o->m.m[1]);
    s = (0.0f < d) ? -1.0f : 1.0f;
    rz = s * (kD * fabsf(d));
    sceVu0AddVector(&o->vel, &o->vel, &C);
    sceVu0AddVector(&o->vel, &o->vel, &D);
    sceVu0ScaleVector(&E, &o->vel, dt);
    sceVu0AddVector(&o->pos, &E, &o->pos);
    rx = 0.0f;
    a = rx * dt;
    sceVu0RotMatrixY(&M, &matrix_from_data_001F2170, WRAP(a));
    sceVu0MulMatrix(&o->m, &o->m, &M);
    y = ry + rz;
    sceVu0RotMatrixX(&M, &matrix_from_data_001F2170, WRAP(y * dt));
    sceVu0MulMatrix(&o->m, &o->m, &M);
    sceVu0RotMatrixZ(&M, &matrix_from_data_001F2170, WRAP(a));
    sceVu0MulMatrix(&o->m, &o->m, &M);
}

#define RND() (0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF))

void FxProc_RandomSpin(FxParticle *o) {
    f32 a;
    f32 b;

    a = o->unk_50.x;
    b = o->unk_60[0];
    o->unk_B0.x = b + b * (-a + (a + a) * RND());
    a = o->unk_50.y;
    b = o->unk_60[1];
    o->unk_B0.y = b + b * (-a + (a + a) * RND());
    a = o->unk_50.z;
    b = o->unk_60[2];
    o->unk_B0.z = b + b * (-a + (a + a) * RND());
    if (o->unk_60[3] == 1.0f) {
        sceVu0RotMatrixX(&o->m, &matrix_from_data_001F2170, WRAP(TWO_PI * RND()));
        sceVu0RotMatrixY(&o->m, &o->m, WRAP(TWO_PI * RND()));
        sceVu0ScaleVector(&o->vel, &o->m.m[2], sqrtf(sceVu0InnerProduct(&o->vel, &o->vel)));
    }
}

void FxProc_FollowEnemy(FxParticle *o) {
    Vec c;
    Vec b;
    Vec a;
    Mtx m;
    s32 it;
    u16 id;
    Actor *p;

    it = 0;
    id = (u32)o->unk_60[0];
    do {
        p = ActorList_Next(&it);
    } while (p != NULL && p->id != id);
    if (p != NULL) {
        o->unk_B0.z = Enemy_GetCurrentParamIdx(p);
    } else {
        o->unk_B0.z = 0.0f;
    }
    sceVu0AddVector(&a, p != NULL ? &p->body->m.m[3] : &matrix_from_data_001F2160, &o->unk_50);
    if (o->local) {
        Fx_GetWorldMatrix(o, &m);
        sceVu0CopyVector(&b, &m.m[3]);
    } else {
        sceVu0CopyVector(&b, &o->pos);
    }
    sceVu0SubVector(&c, &a, &b);
    Mtx_LookDir(&o->m, c.x, c.y, c.z);
}

void FxProc_SpawnRandomChild(FxParticle *o, f32 dt) {
    Mtx m;
    s32 spawn;
    FxEmitter *e;
    s32 id;
    s8 *p;

    spawn = 0;
    if (0.0f != o->unk_60[0] && (*(FxInstance *volatile *)&o->inst)->b2) {
        if (0.0f == o->time) {
            if (o->unk_60[1]) {
                e = o->inst->emitters[o->node];
                {
                    f32 a = o->unk_60[1] * (0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF));

                    o->unk_B0.x = 0.033333335f * (a * (f32)(u32)e->period);
                }
                o->unk_B0.y = 0.0f;
            } else {
                spawn = 1;
            }
        }
        if (o->unk_60[1] && !o->unk_B0.y && o->unk_B0.x < o->time) {
            spawn = 1;
            o->unk_B0.y = 1.0f;
        }
        if (spawn != 0) {
            id = o->unk_60[2];
            if (Sfx_IsLoaded(id) != 0) {
                p = (s8 *)Sfx_Spawn(id, 0, 0, 0);
                Fx_GetWorldMatrix(o, &m);
                Sfx_SetMatrixOrAim(p, &m);
            }
        }
    }
}

static inline Actor *find(u16 id) {
    s32 it = 0;
    Actor *p;

    for (p = ActorList_Next(&it); p; p = ActorList_Next(&it)) {
        if (p->id != 0 && (u16)Enemy_GetCurrentParamIdx(p) == id) {
            return p;
        }
    }
    return 0;
}

static inline f32 wrapAngle(f32 a) {
    f32 bias;
    f32 offset;
    f32 remainder;

    if (PI + a < 0.0f) {
        bias = TWO_PI;
    } else {
        bias = 0.0f;
    }
    offset = PI + (f32)a;
    remainder = offset - (TWO_PI * (s32)(INV_TWO_PI * offset));
    return (remainder + bias) - PI;
}

static inline void orbit(Vec *v, f32 t, Actor *p, FxParticle *o) {
    Mtx m;
    f32 a = PI * t;

    v->y = 100.0f * Angle_Wrap2PiB(a);
    v->z = 0.0f;
    v->w = 1.0f;
    sceVu0RotMatrixY(&m, &matrix_from_data_001F2170, wrapAngle(a));
    sceVu0ApplyMatrix(v, &m, v);
    sceVu0AddVector(v, Enemy_Ptr6F0(p), v);
    v->y += o->unk_50.y;
    v->w = 1.0f;
}

static inline s32 playerAreaLoaded(void) {
    return player_sbss_002022BC && *player_sbss_002022BC;
}

void FxProc_ChaseEnemy(FxParticle *o, f32 dt) {
    FxProcState st;
    u16 id;
    Actor *p;
    s32 done;
    s32 s;
    f32 sp;
    f32 r;
    f32 h;
    f32 t;
    Vec v;
    Vec d;

    st.w = o->state.w;
    id = (u32)o->unk_B0.z;
    if (id) {
        p = find(id);
    } else {
        p = 0;
    }
    if (p == 0) {
        o->life = (f32)(u32)(o->b1 = 0);
        return;
    }
    s = st.chase.phase;
    switch (s) {
    case 0:
        o->vel.x = 0.0f;
        o->vel.y = -100.0f;
        o->vel.z = 0.0f;
        o->vel.w = 0.0f;
        done = 2.0f < o->unk_B0.y;
        if (done) {
            sceVu0CopyVector(&o->vel, &zero_vec_003139A0);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        sp = o->unk_60[0];
        r = o->unk_60[2];
        h = o->unk_60[3];
        t = o->unk_B0.y;
        switch (s) {
        case 0:
        case 1:
        case 2:
            v.x = r;
            orbit(&v, t, p, o);
            break;
        case 3:
            v.x = 2.0f * r;
            orbit(&v, t, p, o);
            break;
        case 4:
            sceVu0CopyVector(&v, Enemy_Ptr6F0(p));
            break;
        }
        sp *= dt;
        sceVu0SubVector(&d, &v, &o->pos);
        if (sp < sqrtf(sceVu0InnerProduct(&d, &d))) {
            sceVu0Normalize(&d, &d);
            sceVu0ScaleVector(&d, &d, sp);
        }
        sceVu0AddVector(&o->pos, &o->pos, &d);
        sceVu0CopyVector(&o->vel, &zero_vec_003139A0);
        if (s == 1) {
            done = Vec_Distance((Vec *)(&v), &o->pos) < 300.0f;
        }
        if (s == 2) {
            done = h < o->unk_B0.y;
        }
        if (s == 3) {
            done = 1.8f * r < Vec_Distance((Vec *)(Enemy_Ptr6F0(p)), &o->pos);
        }
        if (s == 4) {
            done = Vec_Distance((Vec *)(Enemy_Ptr6F0(p)), &o->pos) < 100.0f;
            if (done) {
                EnemyScr_Event2015(
                        p, (u8)(playerAreaLoaded() ? (*player_sbss_002022BC)->id : 0), 3, 0);
                o->life = (f32)(u32)(o->b1 = 0);
            }
        }
        break;
    }
    if (done) {
        st.chase.phase += 1;
        o->unk_B0.y = 0.0f;
    } else {
        o->unk_B0.y += dt;
    }
    o->state.w = st.w;
}

extern const f32 fx_proc_rodata_001FB738[0x2];

void Proj_SpawnAttack(void *, void *, u8, u32);
void Combat_ProcessHitWrap(s32, void *, s8 *, s32);
f64 dpadd(f64, f64);
void GlowFx_Stop(f32, s32);

/* FxProc_InitChase____ */
/* FxProc_InitChase____ */
/* FxProc_InitChase___ */

/* FxProc_InitChase___ */
/* FxProc_InitChase__ */

/* FxProc_InitChase__ */

void FxProc_InitChase(FxParticle *o) {
    s32 it;
    u16 *e;

    o->state.w = 0;
    o->life = 600.0f;
    sceVu0CopyVector(&o->vel, &zero_vec_003139A0);
    it = 0;
    do {
        e = ActorList_Next(&it);
    } while (e != NULL && *e != 0x3C);
    if (e != NULL) {
        o->unk_B0.z = Enemy_GetCurrentParamIdx(e);
        return;
    }
    o->unk_B0.z = 0.0f;
}

void FxProc_FireAtTarget(FxParticle *o, f32 dt) {
    Vec b;
    Vec a;
    Vec out;
    Mtx mtx;
    Vec hit;
    s32 cc;
    FxEmitter *m;
    FxMod *base;
    u8 *p;
    f32 r;
    u16 *n;
    s32 ok;
    s32 t;
    s8 *q;

    m = o->inst->emitters[o->node];
    base = m->mods;
    p = (u8 *)((s32 *)&base[m->x4] + m->x5) + m->x6 * 12;
    p = m->b1 ? p + 0x40 : p;
    p = m->b2 ? p + 0xA0 : p;
    b.x = 0.0f;
    b.y = m->x74.v[1];
    b.w = 1.0f;
    b.z = 0.0f;
    Fx_EvalCurveVec(o->time, &a, &m->x74, NULL, (f32 *)p, m->loop, 0.033333335f * u2f(m->period));
    a.w = 1.0f;
    a.x = 0.0f;
    a.z = 0.0f;
    Fx_GetWorldMatrix(o, &mtx);
    sceVu0ApplyMatrix(&b, &mtx, &b);
    sceVu0ApplyMatrix(&a, &mtx, &a);
    r = o->unk_60[0];
    for (n = ActorList_NextB(); n != NULL; n = ActorList_NextTargetable()) {
        if (*n && Proj_FindTarget(&b, &a, n, &cc, &out, r)) {
            ok = 1;
            goto found;
        }
    }
    cc = 0;
    n = NULL;
    ok = 0;
found:
    if (ok) {
        Proj_SpawnAttack(o->inst, n, cc, o->unk_60[1]);
        o->life = u2f(o->b1 = 0);
        t = o->unk_60[3];
        if (t) {
            q = (s8 *)Sfx_Spawn(t, 0, 0, 0);
            if (q) {
                Sfx_SetPosition(q, &out);
            }
        }
    } else if (Map_LineTest(&o->pos, &a, 3, 6, 0, &hit)) {
        q = (s8 *)Sfx_Spawn(o->unk_60[2], 0, 0, 0);
        if (q) {
            Sfx_SetPosition(q, &hit);
        }
        o->life = u2f(o->b1 = 0);
    }
}

void FxProc_AreaDamage(FxParticle *o, f32 dt) {
    f32 t;
    s32 it;
    Vec pos;
    u16 ta[8];
    Attack d;
    u16 tb[8];
    Mtx m;
    u16 id;
    s32 first;
    s32 i;
    MapObjState *el;
    s32 j;
    MapObjArea *e;
    MapObjArea ***pp;
    Actor *a;

    it = 0;
    a = ActorList_Next(&it);
    if (o->local) {
        Fx_GetWorldMatrix(o, &m);
        sceVu0CopyVector(&pos, &m.m[3]);
    } else {
        sceVu0CopyVector(&pos, &o->pos);
    }
    memcpy(&t, &o->state.timer, 4);
    first = (t == 0.0f);
    t += dt;
    if (o->unk_50.x <= t) {
        t = 0.0f;
    }
    memcpy(&o->state.timer, &t, 4);
    if (!first) {
        return;
    }
    {
        if (o->unk_60[1] == 2.0f) {
            for (i = 0, pp = map_areas; i < 2; i++, pp++) {
                if (*pp != 0 && ((e = **pp)->flags.b & 1)) {
                    for (j = 0; j < e->entry_count; j++) {
                        el = &e->states[j];
                        if (!el->status) {
                            if (Vec_Distance(&el->transform.m[3], &pos) < o->unk_60[0]) {
                                MapObj_PlayAnimWrap(e->id, j);
                            }
                        }
                    }
                }
            }
        }
        if (o->unk_60[1] == 2.0f) {
            return;
        }
        {
            while (a) {
                if (a->id == 0 && o->unk_60[1] == 1.0f) {
                    goto next;
                }
                if (a->id != 0 && o->unk_60[1] == 0.0f) {
                    goto next;
                }
                if (Enemy_IsBusy(a)) {
                    goto next;
                }
                if (o->unk_60[3] == 0.0f) {
                    id = Enemy_GetCurrentParamIdx(a);
                    sceVu0CopyVector(ta, o->hit_ids);
                    for (j = 0; j < 8; j++) {
                        if (id == ta[j]) {
                            id = 0xFFFF;
                            break;
                        }
                    }
                    if (id == 0xFFFF) {
                        goto next;
                    }
                }
                if (Vec_Distance(a ? &a->body->m.m[3].x : &matrix_from_data_001F2160.x, &pos) <
                        o->unk_60[0]) {
                    if (o->inst->b17) {
                        e = (MapObjArea *)&o->inst->attack;
                    } else {
                        e = (MapObjArea *)EnemyType_Get(o->unk_60[2]);
                        memset(&d, 0, 0x40);
                        if (e) {
                            d.hit.head = ((EnemyType *)e)->hit.head;
                            d.hit.tail = ((EnemyType *)e)->hit.tail;
                            d.flags = ((EnemyType *)e)->flags;
                            d.magic = 1;
                        }
                        e = (MapObjArea *)&d;
                    }
                    Combat_ProcessHitWrap(Sfx_GetOwner(o->inst), e, a, 0);
                    id = Enemy_GetCurrentParamIdx(a);
                    sceVu0CopyVector(tb, o->hit_ids);
                    for (j = 0; j < 8; j++) {
                        if (tb[j] == 0xFFFF || id == tb[j]) {
                            tb[j] = id;
                            break;
                        }
                    }
                    sceVu0CopyVector(o->hit_ids, tb);
                }
next:
                a = ActorList_Next(&it);
            }
        }
    }
}

void FxProc_AreaDamageWrap(FxParticle *o, f32 dt) {
    FxProc_AreaDamage(o, dt);
}

void FxProc_InitAreaDamage(FxParticle *o) {
    u16 t[8];

    sceVu0CopyVector(t, o->hit_ids);
    t[7] = 0xFFFF;
    t[6] = 0xFFFF;
    t[5] = 0xFFFF;
    t[4] = 0xFFFF;
    t[3] = 0xFFFF;
    t[2] = 0xFFFF;
    t[1] = 0xFFFF;
    t[0] = 0xFFFF;
    sceVu0CopyVector(o->hit_ids, t);
    o->state.w = 0;
}

void FxProc_DropToGround(FxParticle *o, f32 dt) {
    Vec out;
    Vec lo;
    Vec hi;
    f32 s;
    f32 r;
    f32 h;

    if (5.0f < o->unk_B0.x) {
        o->unk_B0.x = 0;
    } else {
        o->unk_B0.x = o->unk_B0.x + 1.0f;
        return;
    }
    h = 1000.0f;
    lo.x = o->pos.x;
    lo.y = o->pos.y - h;
    lo.z = o->pos.z;
    hi.x = o->pos.x;
    hi.y = o->pos.y + h;
    hi.z = o->pos.z;
    hi.w = 1.0f;
    lo.w = 1.0f;
    if (Map_LineTest(&lo, &hi, 3, 4, 1, &out)) {
        sceVu0CopyVector(&o->pos, &out);
        s = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
        o->vel.y = 0;
        r = s / sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
        o->vel.x *= r;
        o->vel.z *= r;
    } else {
        o->life = (f32)(u32)(o->b1 = 0);
    }
}

static inline f32 jit(f32 a) {
    f32 t = 0.5f - 0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF);

    return t * a;
}

void FxProc_RandomBounce(FxParticle *o) {
    Mtx m;
    Vec out;
    Vec lo;
    Vec hi;
    f32 rx;
    f32 ry;
    f32 h;

    rx = 0.0f;
    if (o->unk_50.x != rx) {
        rx = 0.01745f * o->unk_50.x;
    }
    rx = jit(rx);
    ry = 0.0f;
    ry = (o->unk_50.y != ry) ? 0.01745f * o->unk_50.y : ry;
    ry = jit(ry);
    o->unk_B0.x = 0;
    sceVu0RotMatrixY(&m, &matrix_from_data_001F2170, WRAP(ry));
    sceVu0RotMatrixX(&m, &m, WRAP(rx));
    Mtx_RotateToward(&o->m, o->vel.x, o->vel.z);
    sceVu0MulMatrix(&o->m, &o->m, &m);
    sceVu0ScaleVector(&o->vel, &o->m.m[2], sqrtf(sceVu0InnerProduct(&o->vel, &o->vel)));
    h = 1000.0f;
    lo.x = o->pos.x;
    lo.y = o->pos.y - h;
    lo.z = o->pos.z;
    hi.x = o->pos.x;
    hi.y = o->pos.y + h;
    hi.z = o->pos.z;
    hi.w = 1.0f;
    lo.w = 1.0f;
    if (Map_LineTest(&lo, &hi, 3, 4, 1, &out)) {
        sceVu0CopyVector(&o->pos, &out);
    } else {
        o->life = (f32)(u32)(o->b1 = 0);
    }
}

/* ang < 0.0f | a */
static inline f32 DEG(f32 a) {
    return a ? 0.01745f * a : 0.0f;
}

inline s32 has_FxProc_InitChase__(void) {
    return player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL;
}

void FxProc_ScatterAround(FxParticle *o) {
    f32 h;
    f32 ang;
    f32 r;
    f32 yr;
    f32 a;
    FxInstance *b;
    Vec t;
    Vec w;
    Vec d;

    h = o->unk_60[0];
    ang = o->unk_60[1];
    r = o->unk_50.x;
    yr = o->unk_50.y;
    a = TWO_PI * (1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF));
    r *= 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF);
    d.x = r * cosf(a);
    d.z = r * sinf(a);
    d.y = yr * (1.0f - 2.0f * (1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF)));
    d.w = 0.0f;
    sceVu0AddVector(&o->pos, &o->pos, &d);
    b = o->inst;
    sceVu0SubVector(&t,
            has_FxProc_InitChase__() ? &player_sbss_002022E4->body->ctl.pos
                                     : &matrix_from_data_001F2160,
            &b->m.m[3]);
    sceVu0AddVector(&o->pos, &o->pos, &t);
    o->pos.w = 1.0f;
    o->pos.y += h;
    Actor_GetDirNormalized(player_sbss_002022E4, &w);
    o->pos.x += w.x * o->unk_60[2];
    o->pos.z += w.z * o->unk_60[2];
    if (ang < 0.0f) {
        Actor_GetYawPitch(player_sbss_002022E4, &ang, NULL);
        sceVu0RotMatrixY(&o->m, &matrix_from_data_001F2170, WRAP(ang));
    } else {
        sceVu0RotMatrixY(&o->m, &matrix_from_data_001F2170, WRAP(DEG(ang)));
    }
}

#define POS(p) ((p) ? &(p)->body->m.m[3].x : &matrix_from_data_001F2160.x)

void FxProc_SplashDamage(FxParticle *o, f32 dt) {
    f32 *q;
    s32 it;
    Actor *p;
    u32 id;
    s32 n;
    s32 ok;
    f32 *pos;
    double dz;
    s8 *e;

    if (o->state.w == 0) {
        it = 0;
        p = ActorList_Next(&it);
        id = (u32)o->unk_60[0];
        while (p) {
            n = 0;
            if (p->id != 0 && !Enemy_IsBusy(p)) {
                pos = POS(p);
                q = POS(p);
                dz = pow(pos[2] - o->pos.z, 2.0);
                n += sqrtf(dpadd(pow(q[0] - o->pos.x, 2.0), dz)) < o->unk_50.x;
                ok = 0;
                if (o->pos.y + o->unk_50.y <= POS(p)[1] && POS(p)[1] <= o->pos.y + o->unk_50.z) {
                    ok = 1;
                }
                n *= ok;
                if (n) {
                    if (id && (e = (s8 *)Sfx_Spawn(id, 0, 0, 0))) {
                        Sfx_SetPosition(e, POS(p));
                    }
                    Proj_SpawnAttack(o->inst, p, 0, (u16)(s32)o->unk_60[1]);
                }
            }
            p = ActorList_Next(&it);
        }
        o->state.w = 1;
    }
}

void FxProc_StopLight(FxParticle *o) {
    if ((s32)o->unk_B0.x != -1) {
        GlowFx_Stop(o->unk_60[2], (s32)o->unk_B0.x);
    }
}

void FxProc_UpdateLight(FxParticle *o, f32 dt) {
    Vec v;
    Mtx m;

    if (o->inst->b2) {
        if ((s32)o->unk_B0.x == -1) {
            o->unk_B0.x = GlowFx_Start();
        }
    } else {
        if ((s32)o->unk_B0.x != -1) {
            GlowFx_Stop(o->unk_60[2], (s32)o->unk_B0.x);
            o->unk_B0.x = -1.0f;
        }
    }
    if ((s32)o->unk_B0.x != -1) {
        if (o->local) {
            Fx_GetWorldMatrix(o, &m);
            sceVu0CopyVector(&v, &m.m[3]);
        } else {
            sceVu0CopyVector(&v, &o->pos);
        }
        GlowFx_SetParams((s32)o->unk_B0.x, &v, &o->unk_50, o->unk_60[0], o->unk_60[1]);
    }
}

void FxProc_InitLight(FxParticle *o) {
    Vec v;
    Mtx m;

    *(s32 *)&o->unk_50.w = 0;
    o->unk_B0.x = -1.0f;
    if (o->inst->b2) {
        if ((s32)o->unk_B0.x == -1) {
            o->unk_B0.x = GlowFx_Start();
        }
    } else {
        if ((s32)o->unk_B0.x != -1) {
            GlowFx_Stop(o->unk_60[2], o->unk_B0.x);
            o->unk_B0.x = -1.0f;
        }
    }
    if ((s32)o->unk_B0.x != -1) {
        if (o->local) {
            Fx_GetWorldMatrix(o, &m);
            sceVu0CopyVector(&v, &m.m[3]);
        } else {
            sceVu0CopyVector(&v, &o->pos);
        }
        GlowFx_SetParams(o->unk_B0.x, &v, &o->unk_50, o->unk_60[0], o->unk_60[1]);
    }
}

void FxProc_FollowPlayer(FxParticle *o, f32 dt) {
    s32 k;

    if (0.0f != o->unk_60[0]) {
        f32 v = o->unk_B0.x;

        o->scale.z = v;
        o->scale.y = v;
        o->scale.x = v;
        o->scale.w = 1.0f;
    }
    k = o->unk_60[1];
    if (k == 1) {
        f32 *src;

        if (player_sbss_002022E4) {
            src = Player_GetPosition();
        } else {
            src = &matrix_from_data_001F2160;
        }
        sceVu0CopyVector(&o->pos, src);
    }
}

/* FxProc_SeekNearestEnemy____ */

/* FxProc_SeekNearestEnemy___ */

/* FxProc_SeekNearestEnemy__ */

/* FxProc_SeekNearestEnemy__ */

void FxProc_SeekNearestEnemy(FxParticle *o) {
    Actor *a;
    s32 f;
    f32 pos[4];
    Rec40a m;
    f32 t;

    f = 1;
    if (o->unk_60[0] == 0.0f) {
        f = 0;
    }
    if ((s32)o->unk_60[1] == 0) {
        if (o->local) {
            Fx_GetWorldMatrix(o, &m);
            sceVu0CopyVector(pos, m.v);
        } else {
            sceVu0CopyVector(pos, &o->pos);
        }
        a = Proj_FindNearestEnemy(pos, 1000.0f);
    } else {
        a = player_sbss_002022E4;
    }
    if (a == NULL) {
        o->life = (f32)(u32)(o->b1 = 0);
        o->inst->b2 = 0;
        return;
    }
    if (a->id != 0) {
        sceVu0CopyVector(&o->pos, a != NULL ? &a->body->m.m[3] : &matrix_from_data_001F2160);
    } else {
        sceVu0CopyVector(&o->pos,
                player_sbss_002022E4 != NULL ? Player_GetPosition() : &matrix_from_data_001F2160);
    }
    if (f != 0) {
        t = (f32)(u32) * (u16 *)((s8 *)a->def + 4) * o->unk_60[0];
        o->scale.x = o->scale.y = o->scale.z = t;
        o->scale.w = 1.0f;
        o->unk_B0.x = t;
    }
}

void FxProc_RandomRingPos(FxParticle *o) {
    f32 v[4];
    f32 r = o->unk_50.x;
    f32 h = o->unk_50.y;
    f32 ang = TWO_PI * (0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF));

    r *= 0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF);
    v[0] = r * cosf(ang);
    v[2] = r * sinf(ang);
    v[1] = h * (1.0f - 2.0f * (0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF)));
    v[3] = 0.0f;
    sceVu0AddVector(&o->pos, &o->pos, v);
}

inline s32 has_FxProc_SeekNearestEnemy_(void) {
    return player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL;
}

void FxProc_AimAlongGround(FxParticle *o) {
    f32 ang;
    s32 res[4];
    f32 v[4];
    Mtx m;
    f32 a[4];
    f32 b[4];
    f32 w[4];

    v[0] = o->unk_50.x;
    v[1] = o->unk_50.y;
    v[2] = o->unk_50.z;
    v[3] = 1.0f;
    Actor_GetYawPitch(player_sbss_002022E4, &ang, NULL);
    sceVu0RotMatrixY(&m, &matrix_from_data_001F2170, WRAP(ang));
    sceVu0ApplyMatrix(v, &m, v);
    sceVu0AddVector(v, v,
            has_FxProc_SeekNearestEnemy_() ? &player_sbss_002022E4->body->ctl.pos
                                           : &matrix_from_data_001F2160);
    v[3] = 1.0f;
    sceVu0CopyMatrix(a, has_FxProc_SeekNearestEnemy_() ? &player_sbss_002022E4->body->ctl.pos
                                                       : &matrix_from_data_001F2160);
    sceVu0CopyVector(b, v);
    a[1] = a[1];
    if (Map_LineTest(a, b, 1, 0x22, 1, res) != 0) {
        o->life = o->b1 = 0;
        o->inst->b2 = 0;
    }
    sceVu0CopyVector(&o->pos, v);
    Actor_GetDirNormalized(player_sbss_002022E4, w);
    Mtx_RotateToward(&o->m, w[0], w[2]);
}

void FxProc_ReleaseChild(FxParticle *arg0) {
    FxProcState s;

    s.w = arg0->state.w;
    if (s.child != NULL) {
        Sfx_RequestStop(s.child);
        arg0->state.child = NULL;
    }
}

static inline void spawn(s32 id, Vec *p) {
    s8 *q = (s8 *)Sfx_Spawn(id, 0, 0, 0);

    if (q) {
        Sfx_SetPosition(q, p);
    }
}

static inline s8 *base(void) {
    s32 ok = 0;

    if (player_sbss_002022E4 && player_sbss_002022E4->body) {
        ok = 1;
    }
    return ok ? &player_sbss_002022E4->body->ctl.pos : &matrix_from_data_001F2160;
}

void FxProc_HomingProjectile(FxParticle *o, f32 kk) {
    f32 ang;
    f32 k = kk;
    s32 cc;
    FxProcState s198;
    FxProcState s194;
    f32 ang190;
    f32 a18C;
    Mtx m;
    CollHit r100;
    CollHit rC0;
    Vec vB0;
    Vec vA0;
    Vec v90;
    Vec v80;
    Vec v70;
    Actor *r;
    f32 lim;
    f32 t;
    f32 d;
    s32 s3;
    s32 s2;
    s32 id;
    Actor *n;
    s32 ok;
    f32 w;
    f32 u;
    s8 *q;
    s8 *pos;

    Actor_GetDir(player_sbss_002022E4, &v80);
    r = Proj_FindEnemyInCone(base(), &v80, 1, fx_proc_rodata_001FB738[0], 1.5707964f, 1.5707964f);
    if (r) {
        Actor_GetDir(player_sbss_002022E4, &v70);
        Vec_GetYawPitchBetween(
                base(), &v70, r ? &r->body->m.m[3] : &matrix_from_data_001F2160, &ang190, NULL);
    } else {
        ang190 = 0.0f;
    }
    Actor_GetYawPitch(player_sbss_002022E4, &a18C, 0);
    ang = ang190 + a18C;
    ang190 = ang;
    if (PI < fabsf(ang - o->unk_B0.y)) {
        if (ang < o->unk_B0.y) {
            w = TWO_PI;
        } else {
            w = -TWO_PI;
        }
        ang += w;
    }
    ang -= o->unk_B0.y;
    u = o->unk_50.x ? 0.01745f * o->unk_50.x : 0.0f;
    lim = k * u;
    if (lim < fabsf(ang)) {
        ang = lim * (f32)(ang < 0.0f ? -1 : 1);
    }
    ang += o->unk_B0.y;
    o->unk_B0.y = ang;
    t = o->unk_60[0];
    sceVu0CopyVector(&o->pos, base());
    o->pos.w = 1.0f;
    o->pos.y += o->unk_50.y;
    o->unk_B0.x += t * k;
    t = atan2f(o->unk_B0.x, 190.0f);
    sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(t));
    sceVu0RotMatrixY(&m, &m, WRAP(ang));
    sceVu0CopyMatrix(&o->m, &m);
    sceVu0ScaleVector(&vB0, &o->m.m[1], 10000.0f);
    sceVu0AddVector(&vB0, &vB0, &o->pos);
    s3 = Map_RaycastCapsule(&o->pos, &vB0, 6, 0, &rC0);
    if (s3) {
        sceVu0CopyVector(&vB0, rC0.contact[0]);
        vB0.w = 1.0f;
    }
    s2 = Map_RaycastSegment(&o->pos, &vB0, 0xFF, 0, &r100);
    if (s2) {
        sceVu0CopyVector(&vB0, r100.contact[0]);
        vB0.w = 1.0f;
    }
    d = o->unk_50.z;
    for (n = ActorList_NextB(); n != NULL; n = ActorList_NextTargetable()) {
        if (n->id && Proj_FindTarget(&o->pos, &vB0, n, &cc, &vA0, d)) {
            ok = 1;
            goto found;
        }
    }
    cc = 0;
    n = NULL;
    ok = 0;
found:
    if (ok) {
        sceVu0CopyVector(&vB0, &vA0);
    }
    if (!s2 && !ok && !s3) {
        o->life = u2f(o->b1 = 0);
        return;
    }
    d = o->unk_B0.z;
    t = Vec_Distance(&o->pos, &vB0);
    if (1.5f * d < t) {
        o->life = u2f(o->b1 = 0);
        return;
    }
    o->unk_B0.z = t;
    if (o->state.w == 0) {
        s198.child = Sfx_Spawn((s32)o->unk_60[2], 0, 0, 0);
        o->state.w = s198.w;
    }
    if (ok) {
        id = (u32)o->unk_60[3];
        Proj_SpawnAttack((void *)o->inst, n, cc, 0x2B);
        if (id) {
            spawn(id, (Vec *)(n ? &n->body->m.m[3] : &matrix_from_data_001F2160));
        }
        o->life = u2f(o->b1 = 0);
        return;
    }
    if (s2 || s3) {
        if (s2) {
            Proj_SpawnFromSource(o->inst, &r100, 0x2B);
            sceVu0CopyVector(&v90, r100.contact[0]);
            v90.w = 1.0f;
            spawn(0x2D, &v90);
            o->life = u2f(o->b1 = 0);
        } else {
            sceVu0CopyVector(&v90, rC0.contact[0]);
            v90.w = 1.0f;
        }
        if (o->state.w) {
            s194.w = o->state.w;
            Sfx_SetPosition(s194.child, &v90);
        }
        o->scale.y = Vec_Distance(&v90, &o->pos);
    }
}

void FxProc_InitHoming(FxParticle *o) {
    o->unk_50.w = 1.0f;
    o->unk_B0.x = o->unk_60[1];
    o->unk_B0.z = 100000.0f;
    o->state.w = 0;
    Actor_GetYawPitch(player_sbss_002022E4, &o->unk_B0.y, 0);
}

static inline Actor *find_FxProc_InitChase(u16 id) {
    s32 it;
    Actor *p;

    it = 0;
    for (p = ActorList_Next(&it); p != NULL; p = ActorList_Next(&it)) {
        if (p->id != 0 && (u16)Enemy_GetCurrentParamIdx(p) == id) {
            return p;
        }
    }
    return NULL;
}

static inline s32 ok(void) {
    return player_sbss_002022BC != NULL && *player_sbss_002022BC != NULL;
}

void FxProc_PullTowardEnemy(FxParticle *a0, f32 dt) {
    f32 c[4];
    f32 b[4];
    f32 a[4];
    Actor *p;
    s32 id;
    f32 x60 = a0->unk_60[0];
    f32 x68 = a0->unk_60[2];
    f32 bc;
    f32 len;

    id = (u16)(u32)a0->unk_B0.z;
    if (id != 0) {
        p = find_FxProc_InitChase(id);
    } else {
        p = NULL;
    }
    if (p != NULL) {
        sceVu0AddVector(c, POS(p), &a0->unk_50);
        c[3] = 1.0f;
        if (Vec_Distance(&a0->pos, c) < x68) {
            EnemyScr_Event2015(p, (u8)(ok() ? (*player_sbss_002022BC)->id : 0), 3, 0);
            a0->life = (f32)(u32)(a0->b1 = 0);
        }
        bc = a0->unk_B0.w;
        sceVu0SubVector(b, c, &a0->pos);
        len = sqrtf(sceVu0InnerProduct(&a0->vel, &a0->vel));
        sceVu0Normalize(a, b);
        sceVu0ScaleVector(a, a, -1.0f * bc);
        sceVu0AddVector(&a0->vel, &a0->vel, a);
        sceVu0Normalize(&a0->vel, &a0->vel);
        sceVu0ScaleVector(&a0->vel, &a0->vel, len);
        a0->unk_B0.w -= x60;
    }
}

void FxProc_TrackEnemyBone(FxParticle *a) {
    s32 it;
    Vec d;
    Vec t;
    Vec s;
    Mtx m;
    u16 id;
    u16 *p;
    f32 k;
    f32 r;

    r = 0.05f;
    id = a->unk_60[1];
    it = 0;
    for (p = ActorList_Next(&it); p != 0; p = ActorList_Next(&it)) {
        if (*p != 0 && *p == id) {
            break;
        }
    }
    if (p) {
        a->unk_B0.z = u2f(Enemy_GetCurrentParamIdx(p));
    } else {
        a->unk_B0.z = 0.0f;
    }
    if (p) {
        sceVu0CopyVector(&t, Enemy_Ptr6F0(p));
        if (a->local) {
            Fx_GetWorldMatrix(a, &m);
            sceVu0CopyVector(&s, &m.m[3]);
        } else {
            sceVu0CopyVector(&s, a);
        }
        sceVu0SubVector(&d, &t, &s);
        k = (r - sqrtf(d.x * d.x + d.z * d.z)) / (2.0f * (f32)r);
        k *= 0.001f;
    } else {
        k = 0.0f;
    }
    a->unk_B0.w = k;
}

/* FxProc_SpawnTimed__ */

void FxProc_SpawnTimed(FxParticle *o, f32 dt) {
    s32 id;
    s8 *p;

    if (o->unk_B0.w && o->unk_B0.y < o->pos.y) {
        id = o->unk_60[0];
        o->life = u2f(o->b1 = 0);
        if (Sfx_IsLoaded(id)) {
            p = (s8 *)Sfx_Spawn(id, 0, 0, 0);
            if (p) {
                Sfx_SetPosition(p, &o->unk_B0);
            }
        }
    }
}

void FxProc_SnapToGround(FxParticle *o) {
    s32 fl;
    Vec a;
    Vec b;
    f32 z;

    fl = 0;
    if (o->unk_60[1] == 0.0f) {
        fl = 0x80;
    }
    if (o->unk_60[1] == 1.0f) {
        fl = 4;
    }
    if (o->unk_60[1] == 2.0f) {
        fl = 0x84;
    }
    z = 0.0f;
    a.x = o->pos.x;
    a.y = o->pos.y - z;
    a.z = o->pos.z;
    b.x = o->pos.x;
    b.y = o->pos.y + (z = 10000.0f);
    b.z = o->pos.z;
    b.w = 1.0f;
    a.w = 1.0f;
    o->unk_B0.w = Map_LineTest(&a, &b, 1, (u8)fl, 1, &o->unk_B0);
}

void FxProc_AttachRotated(FxParticle *o, f32 dt) {
    f32 m[4][4];
    f32 v[4];

    v[0] = o->unk_50.x;
    v[1] = o->unk_50.y;
    v[2] = o->unk_50.z;
    v[3] = 1.0f;
    Actor_BuildRotMatrix(player_sbss_002022E4, m);
    sceVu0ApplyMatrix((f32 *)o, m, v);
    sceVu0CopyMatrix(&o->m, m);
    sceVu0CopyVector(&o->m.m[3], &matrix_from_data_001F2160);
}

void FxProc_AttachRotatedB(FxParticle *o) {
    f32 m[4][4];
    f32 v[4];

    v[0] = o->unk_50.x;
    v[1] = o->unk_50.y;
    v[2] = o->unk_50.z;
    v[3] = 1.0f;
    Actor_BuildRotMatrix(player_sbss_002022E4, m);
    sceVu0ApplyMatrix((f32 *)o, m, v);
    sceVu0CopyMatrix(&o->m, m);
    sceVu0CopyVector(&o->m.m[3], &matrix_from_data_001F2160);
}

void FxProc_RandomWander(FxParticle *o) {
    Mtx m;
    Vec lo;
    Vec hi;
    s32 ok;
    f32 up;
    f32 dn;
    f32 a;
    f32 rx;

    o->pos.x += o->unk_50.x * ((0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF)) - 0.5f);
    o->pos.z += o->unk_50.z * ((0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF)) - 0.5f);
    if (o->unk_60[2]) {
        ok = 1;
    } else {
        up = (0.0f < o->unk_60[1]) ? o->unk_60[1] : 1000.0f;
        dn = (0.0f < o->unk_60[1]) ? o->unk_60[1] : 1000.0f;
        lo.x = o->pos.x;
        lo.y = o->pos.y - dn;
        lo.z = o->pos.z;
        hi.x = o->pos.x;
        hi.y = o->pos.y + up;
        hi.z = o->pos.z;
        hi.w = 1.0f;
        lo.w = 1.0f;
        ok = Map_LineTest(&lo, &hi, 3, 4, 1, &o->pos);
    }
    o->pos.y += o->unk_50.y;
    if (!ok) {
        o->life = u2f(o->b1 = 0);
        return;
    }
    rx = 0.0f;
    if (rx == o->unk_60[0]) {
        return;
    }
    rx = (o->unk_60[0] != rx) ? 0.01745f * o->unk_60[0] : rx;
    a = 0.5f * rx;
    sceVu0RotMatrixZ(&m, &matrix_from_data_001F2170,
            WRAP(a * (0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF))));
    sceVu0RotMatrixY(&m, &m, WRAP(TWO_PI * (0.000015259022f * (f32)(u32)(Rand_Next() & 0xFFFF))));
    sceVu0CopyMatrix(&o->m, &m);
}

inline s32 has_FxProc_InitChase(void) {
    return player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL;
}

void FxProc_ScaleByDistance(FxParticle *o, f32 dt) {
    f32 a, b, c, d;
    f32 pos[4];
    Rec40a m;
    f32 t;
    FxEmitter *p;

    a = o->unk_60[0];
    b = o->unk_60[1];
    c = o->unk_60[2];
    d = o->unk_60[3];
    if (o->local) {
        Fx_GetWorldMatrix(o, &m);
        sceVu0CopyVector(pos, m.v);
    } else {
        sceVu0CopyVector(pos, &o->pos);
    }
    t = Vec_Distance(pos, has_FxProc_InitChase() ? &player_sbss_002022E4->body->ctl.pos
                                                 : &matrix_from_data_001F2160);
    if (c < t) {
        a = a;
    } else if (t < d) {
        a = b;
    } else {
        a = b + (a - b) * (t - d) / (c - d);
    }
    p = o->inst->emitters[o->node];
    if (p->x2A & 0x10) {
        o->color.w = o->color.w * a;
    } else {
        o->color.w = a * p->xAC.v;
    }
    if (127.0f < o->color.w) {
        o->color.w = 127.0f;
    }
}

/* Bitfield setter on an object's flag byte at 0x114. */

void FxProc_SetDone(FxParticle *o) {
    o->b3 = 1;
}

/* FxProc_RandomJitter__ */

void FxProc_RandomJitter(FxParticle *o) {
    f32 v[4];
    Mtx m;
    s32 i;
    f32 *r;
    f32 *q;
    f32 *p;

    p = v;
    q = p;
    r = (f32 *)o;
    for (i = 0; i < 3; i++) {
        *q++ = r[0x18] * (0.000015259022f * (f32)((u32)(Rand_Next() & 0xFFFF) & 0xFFFF) - 0.5f);
        r++;
    }
    v[3] = 0.0f;
    Fx_GetWorldMatrix(o, &m);
    sceVu0ApplyMatrix(v, &m, v);
    o->vel.x += p[0];
    o->vel.y += v[1];
    o->vel.z += v[2];
    if (o->unk_60[3] != -1.0f) {
        for (i = 0; i < 3; i++) {
            o->unk_30[i] = 0.000015259022f * (f32)((u32)(Rand_Next() & 0xFFFF) & 0xFFFF);
        }
        o->unk_30[3] += (0.000015259022f * (f32)((u32)(Rand_Next() & 0xFFFF) & 0xFFFF) - 0.5f) *
                        DEG(o->unk_60[3]);
    }
}

void FxProc_AimAtEnemyCone(FxParticle *a) {
    f32 ang;
    Vec p;
    Vec f;
    Vec e;
    Vec d;
    Mtx m;
    Mtx s;
    Vec lo;
    Vec hi;
    f32 x;
    f32 deg;
    s32 ok;
    s8 *base;
    f32 u;
    Actor *r;

    deg = 0.0f;
    x = a->unk_60[0];
    if (a->unk_60[1] != deg) {
        deg = 0.01745f * a->unk_60[1];
    }
    Actor_GetDirNormalized(player_sbss_002022E4, &f);
    ok = 0;
    if (player_sbss_002022E4 && player_sbss_002022E4->body) {
        ok = 1;
    }
    base = ok ? &player_sbss_002022E4->body->ctl.pos : &matrix_from_data_001F2160;
    r = Proj_FindEnemyInCone(base, &f, 0, x, PI, deg);
    if (r) {
        sceVu0CopyVector(&p, r ? &r->body->m.m[3] : &matrix_from_data_001F2160);
    } else {
        sceVu0CopyVector(&e, &a->unk_50);
        e.w = 1.0f;
        Actor_GetYawPitch(player_sbss_002022E4, &ang, 0);
        Player_GetPos(&d);
        sceVu0RotMatrixY(&m, (s32 *)&matrix_from_data_001F2170,
                (PI + ang) - TWO_PI * (f32)(s32)((PI + ang) * INV_TWO_PI) +
                        ((PI + ang) < 0.0f ? TWO_PI : 0.0f) - PI);
        sceVu0ApplyMatrix(&e, &m, &e);
        sceVu0AddVector(&e, &e, &d);
        sceVu0CopyVector(&p, &e);
    }
    hi.x = lo.x = p.x;
    u = 200.0f;
    lo.y = p.y - u;
    lo.z = p.z;
    lo.w = hi.w = 1.0f;
    hi.y = p.y + u;
    hi.z = p.z;
    if (Map_LineTest(&lo, &hi, 1, 4, 1, &p)) {
        sceVu0CopyVector(a, &p);
        a->pos.y -= 5.0f;
        Actor_BuildRotMatrix(player_sbss_002022E4, &s);
        Mtx_RotateToward(&a->m, s.m[2].x, s.m[2].z);
        return;
    }
    a->life = u2f(a->b1 = 0);
    a->inst->b2 = 0;
}

void FxProc_StopAtWall(FxParticle *o, f32 dt) {
    Vec out;
    Vec a;
    Vec b;
    f32 h = o->unk_60[1];

    a.x = o->pos.x;
    a.y = o->pos.y - h;
    a.z = o->pos.z;
    b.x = o->pos.x;
    b.y = o->pos.y + h;
    b.z = o->pos.z;
    b.w = 1.0f;
    a.w = 1.0f;
    if (Map_LineTest(&a, &b, 3, 4, 1, &out)) {
        sceVu0CopyVector(&o->pos, &out);
        return;
    }
    o->life = (f32)(u32)(o->b1 = 0);
}

void FxProc_SlideOnSurface(FxParticle *o) {
    Vec out;
    Vec lo;
    Vec hi;
    f32 h;
    f32 s;
    f32 r;

    h = o->unk_60[0];
    lo.x = o->pos.x;
    lo.y = o->pos.y - h;
    lo.z = o->pos.z;
    hi.x = o->pos.x;
    hi.y = o->pos.y + h;
    hi.z = o->pos.z;
    hi.w = 1.0f;
    lo.w = 1.0f;
    if (Map_LineTest(&lo, &hi, 3, 4, 1, &out)) {
        sceVu0CopyVector(&o->pos, &out);
        s = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
        o->vel.y = 0;
        r = s / sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
        o->vel.x *= r;
        o->vel.z *= r;
        Mtx_RotateToward(&o->m.m[0], o->m.m[2].x, o->m.m[2].z);
    } else {
        o->life = (f32)(u32)(o->b1 = 0);
    }
}

void FxProc_AimAtBestTarget(FxParticle *a) {
    f32 ang;
    Vec p;
    Vec e;
    Mtx m;
    Vec hit;
    Vec lo;
    Vec hi;
    Mtx s;
    Mtx q;
    f32 dy;
    f32 deg;
    Actor *r;
    s32 ok;
    s32 ok2;
    f32 x;
    s8 *base;

    deg = 0.0f;
    x = a->unk_60[0];
    deg = (a->unk_60[1] != deg) ? 0.01745f * a->unk_60[1] : deg;
    dy = a->unk_60[2];
    base = player_sbss_002022E4 ? &player_sbss_002022E4->body->rot : &matrix_from_data_001F2150;
    r = Proj_FindBestTarget(&a->pos, base, x, deg, 0.0f, 0);
    if (r) {
        sceVu0CopyVector(&p, r ? &r->body->m.m[3] : &matrix_from_data_001F2160);
    } else {
        sceVu0CopyVector(&e, &a->unk_50);
        e.w = 1.0f;
        Actor_GetYawPitch(player_sbss_002022E4, &ang, 0);
        sceVu0RotMatrixY(&m, (s32 *)&matrix_from_data_001F2170,
                (PI + ang) - (f32)(s32)((PI + ang) * INV_TWO_PI) * TWO_PI +
                        ((PI + ang) < 0.0f ? TWO_PI : 0.0f) - PI);
        sceVu0ApplyMatrix(&e, &m, &e);
        ok = 0;
        if (player_sbss_002022E4 && player_sbss_002022E4->body) {
            ok = 1;
        }
        sceVu0AddVector(
                &e, &e, ok ? &player_sbss_002022E4->body->ctl.pos : &matrix_from_data_001F2160);
        sceVu0CopyVector(&p, &e);
    }
    ok2 = 0;
    if (player_sbss_002022E4 && player_sbss_002022E4->body) {
        ok2 = 1;
    }
    sceVu0CopyMatrix(&lo, ok2 ? &player_sbss_002022E4->body->ctl.pos : &matrix_from_data_001F2160);
    sceVu0CopyVector(&hi, &p);
    hi.y += dy;
    if (Map_LineTest(&lo, &hi, 1, 0x22, 0, &hit)) {
        a->life = u2f(a->b1 = 0);
        a->inst->b2 = 0;
    }
    sceVu0CopyVector(a, &hi);
    Actor_BuildRotMatrix(player_sbss_002022E4, &s);
    Mtx_RotateToward(&q, s.m[2].x, s.m[2].z);
    sceVu0CopyMatrix(&a->m, &q);
}

inline s32 has_FxProc_MoveToward(void) {
    return player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL;
}

void FxProc_MoveToward(FxParticle *o, f32 dt) {
    Vec t;
    Vec u;
    f32 d;
    f32 r;
    f32 len;

    d = o->unk_60[0];
    r = o->unk_B0.w;
    sceVu0SubVector(&t,
            has_FxProc_MoveToward() ? &player_sbss_002022E4->body->ctl.pos
                                    : &matrix_from_data_001F2160,
            &o->pos);
    len = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
    sceVu0Normalize(&u, &t);
    sceVu0ScaleVector(&u, &u, -1.0f * r);
    sceVu0AddVector(&o->vel, &o->vel, &u);
    sceVu0Normalize(&o->vel, &o->vel);
    sceVu0ScaleVector(&o->vel, &o->vel, len);
    o->unk_B0.w -= d;
}

void FxProc_InitTowardEnemy(FxParticle *arg0) {
    Vec sp30;
    Vec sp20;
    f32 d;

    sceVu0CopyVector(&sp20, (void *)((s32)Enemy_Ptr6F0((void *)(*(s32 *)&player_sbss_002022E4))));
    sceVu0SubVector(&sp30, &sp20, &arg0->pos);
    d = sqrtf(sp30.x * sp30.x + sp30.z * sp30.z);
    d = (0.05f - d) / 0.1f;
    d *= 0.001f;
    arg0->unk_B0.w = d;
}

static inline Actor *find_FxProc_MoveToward(s32 *it, FxProcState *k) {
    Actor *p;
    u16 kid;

    *it = 0;
    p = ActorList_Next(it);
    if (p != NULL) {
        kid = k->seek.target;
        do {
            if (p->id != 0 && (u16)Enemy_GetCurrentParamIdx(p) == kid) {
                return p;
            }
            p = ActorList_Next(it);
        } while (p != NULL);
    }
    return NULL;
}

void FxProc_SeekEnemyInCone(FxParticle *o, f32 dt) {
    FxProcState k;
    s32 it;
    FxProcState k2;
    Vec b0;
    Mtx m;
    Vec v60;
    Vec v50;
    Actor *p;
    u16 id;
    f32 s;
    f32 h;
    f32 t;

    k.w = o->state.w;
    p = NULL;
    if ((u16)k.w != 0) {
        p = find_FxProc_MoveToward(&it, &k);
    }
    if (p == NULL || (p != NULL && Enemy_IsBusy(p) != 0)) {
        Fx_GetWorldMatrix(o, &m);
        p = Proj_FindEnemyInCone(
                &m.m[3], &m.m[2], 1, fx_proc_rodata_001FB738[0], 1.5707964f, 1.5707964f);
        if (p != NULL) {
            s = o->unk_B0.w;
            id = Enemy_GetCurrentParamIdx(p);
            k2.w = o->state.w;
            k2.seek.target = id;
            k2.seek.to_point = id == 0 && k2.seek.to_point == 1;
            k2.seek.unk_3 = 0;
            o->state.w = k2.w;
            o->unk_B0.w = s;
        }
    }
    if (p != NULL) {
        sceVu0CopyVector(&b0, Enemy_Ptr6F0(p));
    } else if (k.seek.to_point) {
        sceVu0CopyVector(&b0, &o->unk_B0);
        b0.w = 1.0f;
    }
    if (p != NULL || k.seek.to_point) {
        h = o->unk_60[0];
        t = o->unk_B0.w;
        sceVu0SubVector(&v60, &b0, &o->pos);
        s = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
        sceVu0Normalize(&v50, &v60);
        sceVu0ScaleVector(&v50, &v50, -1.0f * t);
        sceVu0AddVector(&o->vel, &o->vel, &v50);
        sceVu0Normalize(&o->vel, &o->vel);
        sceVu0ScaleVector(&o->vel, &o->vel, s);
        o->unk_B0.w = o->unk_B0.w - h;
    }
}

void FxProc_InitSeekCone(FxParticle *o) {
    FxProcState k;
    FxProcState k2;
    Vec b0;
    Vec a0;
    Vec v90;
    Vec v80;
    Mtx m;
    Actor *p;
    u16 id;
    f32 t;

    k.seek.target = 0;
    k.seek.unk_3 = 0;
    k.seek.to_point = 1;
    o->state.w = k.w;
    sceVu0CopyVector(&b0, &o->inst->m.m[3]);
    b0.w = 1.0f;
    sceVu0CopyVector(&a0, &o->inst->m.m[2]);
    p = Proj_FindEnemyInCone(&b0, &a0, 1, fx_proc_rodata_001FB738[0], 1.5707964f, 1.5707964f);
    if (p != NULL) {
        sceVu0CopyVector(&v80, Enemy_Ptr6F0(p));
        sceVu0SubVector(&v90, &v80, &o->pos);
        t = (0.05f - sqrtf(v90.x * v90.x + v90.z * v90.z)) / 0.1f;
        t *= 0.001f;
        id = Enemy_GetCurrentParamIdx(p);
    } else {
        o->unk_50.w = 1.0f;
        Actor_BuildRotMatrix(player_sbss_002022E4, &m);
        sceVu0ApplyMatrix(&o->unk_B0, &m, &o->unk_50);
        t = 0.0f;
        id = 0;
    }
    k2.w = o->state.w;
    k2.seek.target = id;
    k2.seek.to_point = id == 0 && k2.seek.to_point == 1;
    k2.seek.unk_3 = 0;
    o->state.w = k2.w;
    o->unk_B0.w = t;
}

FxProcFlags FxTable_GetFlags(u16 i) {
    FxProcFlags t;

    t.bits = fx_proc_flags_001F1E60[i].bits;
    return t;
}

s32 FxTable_CallEnd(u16 i, FxParticle *o) {
    if (i >= 29) {
        return 0;
    }
    fx_proc_table_001F1EA0[i].end(o);
    return 1;
}

s32 FxTable_CallUpdate(u16 i, FxParticle *o, f32 dt) {
    if (i >= 29) {
        return 0;
    }
    fx_proc_table_001F1EA0[i].update(o, dt);
    return 1;
}

s32 FxTable_CallInit(u16 i, FxParticle *o) {
    if (i >= 29) {
        return 0;
    }
    fx_proc_table_001F1EA0[i].init(o);
    return 1;
}

void FxProc_NopA(FxParticle *o) {}

void FxProc_NopB(FxParticle *o, f32 dt) {}

void FxProc_NopC(FxParticle *o, f32 dt) {}

void FxProc_InitAtOrigin(FxParticle *o) {
    sceVu0CopyVector(o->hit_ids, (f32 *)&zero_vec_003139A0);
    o->state.w = 0;
}

/* .rodata */
const f32 fx_proc_rodata_001FB738[0x2] = { 100000.0f, 0.0f };
