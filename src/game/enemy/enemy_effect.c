#include "game/math.h"
#include "game/data.h"
#include "game/enemy.h"
#include "sdk/libvu0.h"
#include "game/model.h"
#include "game/map.h"

void Enemy_Set5B3b7(Actor *, int);
u8 EnemyScr_Event2005Turn(Actor *, s16);
u8 EnemyScr_Event2003React(Actor *, s16);

void Enemy_AttachEffect(Actor *a, u8 slot, s16 id, s8 dx, s8 dy, u8 flags) {
    f32 scale;
    f32 x;
    f32 y;
    ActorCtl *s;
    MdlInst *m;
    ActorPart *e;
    ActorMotion *r;
    u32 i;

    scale = 1.0f;
    if ((u8)Enemy_Get5B5mF(a) & 4) {
        scale = 0.75f;
    }
    if (id == -1) {
        return;
    }
    if (id >= 1000 && slot != 0xFF) {
        e = Enemy_GetPart(a, slot);
        e->unk_150 = 1.0f;
        e->id = a->motions[id - 1000].motion;
        e->unk_148 = scale * (u2f(a->motions[id - 1000].unk_1) * 0.0078125f);
        e->unk_144 = 0;
        return;
    }
    i = (u16)id;
    s = &a->body->ctl;
    r = &s->motions[i];
    x = 0.033333335f * (f32)(dx + r->unk_2.unk_0);
    y = 0.033333335f * (f32)(dy + r->unk_2.unk_5);
    if (flags & 2) {
        x = 0.0f;
        s->inst->unk_1C = 0;
    } else if (flags & 1) {
        m = s->inst;
        if (m->motion_w == r->motion &&
                !(m->frame < Mdl_GetMotionLength((void *)(*s->model), r->motion))) {
            x = 0.0f;
            m->unk_1C = 0;
        }
    }
    Mdl_SetBoneRotation(
            s->inst, s->motions[i].motion, scale * (u2f(s->motions[i].unk_1) * 0.0078125f), x, y);
    sceVu0CopyVector(&s->body->unk_A0, &zero_vec_003139A0);
}

/* Enemy_SetMotion through Enemy_UpdateMotion: one translation unit. Enemy_SetMotion
   is static here, so CodeWarrior knows which registers it keeps and its
   callers do not reload them (Enemy_StartIdleMotion, Enemy_UpdateMotion). */

static void Enemy_SetMotion(void *p, s16 v, s8 b, s8 c, s32 d) {
    Actor *a = p;

    a->enemy.unk_122 = v;
    a->enemy.unk_124 = b;
    a->enemy.unk_125 = c;
    a->enemy.unk_126 = d;
    if ((v >= 8 && v < 12) || (v >= 16 && v < 19) || (v >= 40 && v < 44) || (v >= 48 && v < 51)) {
        a->enemy.unk_5_6 = 1;
    } else {
        a->enemy.unk_5_6 = 0;
    }
}

void Enemy_SelectMotion(Actor *a, u8 kind, s16 v, s32 a3) {
    s16 id = -1;

    switch (kind) {
    case 0:
        if (v == 0 && (a->enemy.unk_104[a->enemy.unk_0_0] & 0x400)) {
            v = !((Rand_Next() & 3) != 0);
        }
        id = (a->enemy.unk_0_0 << 5) + (v | a->enemy.unk_0_2);
        break;
    case 1:
        id = (a->enemy.unk_0_0 << 5) + 2;
        break;
    case 2:
        id = (a->enemy.unk_0_0 << 5) + 3;
        break;
    case 3:
        id = v + ((a->enemy.unk_0_0 << 5) + 4) + a->enemy.unk_0_1 * 2;
        break;
    case 4:
        if (a->enemy.unk_0_3 < 4) {
            id = a->enemy.unk_0_3 + ((a->enemy.unk_0_0 << 5) + 8);
        } else {
            id = (a->enemy.unk_0_3 - 4) + ((a->enemy.unk_0_0 << 5) + 0x10);
        }
        break;
    case 7:
        id = (a->enemy.unk_0_0 << 5) + 0x14;
        break;
    case 8:
        id = (a->enemy.unk_0_0 << 5) + 0x15;
        break;
    case 9:
        id = (a->enemy.unk_0_0 << 5) + 0x16;
        break;
    case 13:
        id = (a->enemy.unk_0_0 << 5) + 0x1A;
        break;
    case 14:
        id = (a->enemy.unk_0_0 << 5) + 0x1B;
        break;
    case 15:
        id = (a->enemy.unk_0_0 << 5) + 0x1C;
        break;
    case 16:
        id = (a->enemy.unk_0_0 + 0xA0) + v * 2;
        break;
    case 0xFF:
        id = v;
        break;
    }
    if (id != -1) {
        Enemy_SetMotion(a, id, 5, 0, a3);
    }
}

s32 Enemy_StartIdleMotion(Actor *o) {
    if (Enemy_Get5B1b5(o) == 0) {
        Enemy_SetMotion(o, (o->enemy.unk_0_0) * 32 + 0x13, 0, 0, 2);
        Enemy_Set5B1b5(o, 1);
    }
    return 0;
}

u8 Enemy_TryStartMoveMotion(Actor *o) {
    u8 r;
    s16 k = (o->enemy.unk_3_4 & 3) + (o->enemy.unk_0_0 * 32 + 12);

    r = EnemyScr_Event2009Move(o, k);
    if (!r) {
        Enemy_SetMotion(o, k, 0, 0, 2);
    }
    Enemy_Set5B1b5(o, 1);
    return r;
}

u8 Enemy_TryStartTurnMotion(Actor *a) {
    u8 r;
    s16 v;

    v = (a->enemy.unk_0_0 << 5) + 0x19;
    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        v = (a->enemy.unk_0_0 << 5) + 0x17;
        a->enemy.unk_6_0 = 1;
    } else if ((u8)Enemy_Get5B2b6w2(a) == 1) {
        v = (a->enemy.unk_0_0 << 5) + 0x17;
    }
    r = EnemyScr_Event2005Turn(a, v);
    if (r == 0) {
        Enemy_SetMotion(a, v, 0, 0, 2);
    }
    Enemy_Set5B1b5(a, 1);
    return r;
}

u8 Enemy_TryStartAttackMotion(Actor *a, u8 b, u8 c) {
    u8 r;
    s16 v;

    if (b == 0xFF) {
        v = (a->enemy.unk_0_0 << 5) + 0x18;
    } else {
        v = Enemy_GetPartAngle(a, b);
        v += (s16)(a->enemy.unk_0_0 + 2 + c * 2);
    }
    r = EnemyScr_Event2004Attack(a, v, (u8)b);
    if (r == 0) {
        Enemy_SetMotion(a, v, 0, 0, 2);
    }
    Enemy_Set5B1b5(a, 1);
    return r;
}

u8 Enemy_TryStartReactMotion(Actor *a, u8 b) {
    s16 v;
    u8 r;

    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        v = a->enemy.unk_0_0 * 32 + 0x17;
    } else if ((u8)Enemy_Get5B2b6w2(a) == 1) {
        v = a->enemy.unk_0_0 * 32 + 0x17;
    } else if (b == 0xFF) {
        v = a->enemy.unk_0_0 * 32 + 0x18;
    } else {
        v = Enemy_GetPartAngle(a, b);
        v += (s32)a->enemy.unk_0_0;
    }
    r = EnemyScr_Event2003React(a, v);
    if (r == 0) {
        Enemy_SetMotion(a, v, 0, 0, 2);
    }
    Enemy_Set5B1b5(a, 1);
    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        a->enemy.unk_6_0 = 1;
    }
    return r;
}

static inline void jump(Actor *a, f32 dt) {
    Vec t;
    ActorCtl *p = &a->body->ctl;

    p->unk_50.y = 333.2f * (u2f(a->def->unk_246) / 4096.0f);
    sceVu0ScaleVector(&t, &p->unk_50, dt);
    sceVu0AddVector(&p->pos, &t, &p->pos);
    Enemy_Set5B2b6w2(a, 1);
}

void Enemy_UpdateMotion(Actor *a, f32 dt) {
    u8 i;
    u32 j;
    ActorPart *e;
    f32 rem;
    f32 over;
    f32 lim;
    f32 t;
    MdlInst **s;
    f32 *pc;

    rem = dt;
    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        if (a->enemy.unk_6_0) {
            jump(a, dt);
            a->enemy.unk_6_0 = 0;
        }
    } else {
        a->enemy.unk_6_0 = 0;
    }
    if ((u8)Enemy_Get5B2b6w2(a) == 1 && Enemy_Get5B2b5(a)) {
        Enemy_Set5B2b6w2(a, 0);
        Enemy_SetMotion(a,
                Enemy_IsDead(a) ? (s16)((a->enemy.unk_0_0 << 5) + 0x1F)
                                : (s16)((a->enemy.unk_0_0 << 5) + 0x1E),
                5, 0, 2);
        Enemy_Set5B1b5(a, 1);
    }
    for (i = 0; (rem > 0.0f) && i < 4; i++) {
        if (a->enemy.unk_122 >= 0) {
            if (a->enemy.unk_120 < 0) {
                a->enemy.unk_126 = 2;
            }
            Enemy_AttachEffect(a, 0xFF, a->enemy.unk_122, a->enemy.unk_124, a->enemy.unk_125,
                    a->enemy.unk_126);
            a->enemy.unk_120 = a->enemy.unk_122;
            a->enemy.unk_122 = -1;
        }
        if (Enemy_Get5B5b7(a)) {
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        } else if (Enemy_Get5B1b3(a)) {
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        } else if (Enemy_Get5B1b4(a) && !a->enemy.unk_0_7) {
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        } else {
            over = 0.0f;
            lim = Enemy_PlayModelAnim(a, Enemy_GetMotion(a));
            s = &a->body->ctl.inst;
            (*s)->prev_frame = (*s)->frame;
            (*s)->frame = (*s)->frame + rem * (*s)->unk_14;
            pc = &(*s)->frame;
            if (!((*s)->frame <= lim)) {
                over = (*s)->frame - lim;
                (*s)->frame = lim;
            }
            rem = over;
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        }
        if (!(rem <= 0.0f)) {
            Enemy_Set5B1b5(a, 0);
            Enemy_Set5B3b7(a, 0);
            if ((u8)Enemy_Get5B2b6w2(a) == 2) {
                jump(a, dt);
            }
            if ((u8)Enemy_Get5B2b6w2(a) == 1) {
                Enemy_SetMotion(a, (a->enemy.unk_0_0 << 5) + 0x1D, 5, 0, 1);
                Enemy_Set5B1b5(a, 1);
            } else if (!a->enemy.unk_0_7) {
                if (!Enemy_IsDead(a) && !(u8)EnemyScr_Event2002(a)) {
                    rem = 0.0f;
                }
            } else {
                if (!(u8)EnemyScr_Event2016(a)) {
                    rem = 0.0f;
                }
            }
        }
    }
    if (!a->enemy.unk_0_7 && !(rem <= 0.0f) && Enemy_IsDead(a)) {
        Enemy_Set5B2b0(a, 1);
        Enemy_SetStateResetTimer(a, 1);
    }
    for (j = 0; j < a->part_count; j++) {
        e = Enemy_GetPart(a, j);
        if (e->unk_150 != 0.0f) {
            lim = Mdl_GetMotionLength((void *)(*a->body->ctl.model), e->id);
            t = e->unk_144;
            t += dt * e->unk_148;
            if (!(t <= lim)) {
                t -= lim;
            }
            e->unk_144 = t;
        }
    }
}

void Enemy_Clear5B7b7(Actor *o) {
    int v = 0;

    o->enemy.unk_7_7 = v;
}

u64 Enemy_Get5B7b7(Actor *arg0) {
    return arg0->enemy.unk_7_7;
}

void Enemy_ResetVectors(void *o_in, u8 unused1) {
    Actor *o = (Actor *)o_in;
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d[4];

    sceVu0CopyVector(a, &o->enemy.unk_70[4]);
    sceVu0CopyVector(b, &o->enemy.unk_70[5]);
    sceVu0CopyVector(c, &o->body->ctl.body->pos.x);
    sceVu0CopyVector(d, ((f32 *)o->body->ctl.body) + 8);
}

s32 Enemy_RaycastMapA(MapObjArea *o, CollHit *out, CollSegment *v, u8 m2, u8 m1) {
    CollSegment c;
    u16 i;

    c = *v;
    if (m1 & 1) {
        MapColl_SphereCastAll(o, out, c.p, m2, 0);
    }
    if ((m1 & 2) && o != 0) {
        for (i = 0; i < o->entry_count; i++) {
            MapColl_SphereCast(o, out, c.p, i, m2, 0);
        }
    }
    return (s32)out->group_counts;
}

s32 Enemy_RaycastMapB(MapObjArea *o, CollHit *res, CollLine *ray, u8 a3, u8 f) {
    CollLine r;
    u16 j;

    r = *ray;
    if (f & 1) {
        MapColl_CapsuleCastAll(o, res, r.start, a3, 1);
        if (res->group_counts) {
            return (s32)res->group_counts;
        }
    }
    if ((f & 2) && o) {
        for (j = 0; j < o->entry_count; j++) {
            MapColl_CapsuleCast(o, res, r.start, j, a3, 1);
            if (!(res->group_counts != 0) == 0) {
                return (s32)res->group_counts;
            }
        }
    }
    return (s32)res->group_counts;
}

s32 Enemy_RaycastMapC(MapObjArea *o, CollHit *res, CollLine *src, u8 mode, u8 fl) {
    CollLine ray;
    u16 i;

    ray = *src;
    if (fl & 1) {
        MapColl_CapsuleCastAll(o, res, ray.start, mode, 0);
    }
    if ((fl & 2) && o != NULL) {
        for (i = 0; i < o->entry_count; i++) {
            MapColl_CapsuleCast(o, res, ray.start, i, mode, 0);
        }
    }
    return (s32)res->group_counts;
}
