#include "game/fx.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/effect.h"
#include "game/player.h"

static inline u8 flags(FxHitRule *e) {
    u8 r = 0;

    if (e->flags == 0) {
        return 0;
    }
    if (e->player) {
        r |= 1;
    }
    if (e->enemy_1) {
        r |= 2;
    }
    if (e->enemy_2) {
        r |= 4;
    }
    if (e->enemy_3) {
        r |= 8;
    }
    return r;
}

s32 Attack_SpawnHitEffect(FxParticle *o, Actor *a, s32 a2, AttackHit *hit, s32 mode) {
    FxHitRule *found[4];
    Mtx M;
    Mtx M2;
    FxHitRule **pp;
    s32 res;
    FxEvent *q;
    FxHitRule *e;
    FxEmitter *rec;
    s32 k;
    s32 j;
    s32 i;
    s32 any;
    u8 m;
    s32 mask;
    s32 n4;

    res = 0;
    rec = ((FxEmitter **)(*(s8 **)((s32)o + 0x90) + 0x210))[*(u16 *)((s32)o + 0x94)];
    e = (FxHitRule *)(rec->x6 * 12 +
                      (rec->x5 * 4 + ((s32)((u8 *)(rec->mod_count * 20) + (s32)rec))) + 0x108);
    any = 0;
    mask = 0;
    if (a->id == 0) {
        mask |= 1;
    } else {
        mask |= 6;
    }
    if (a->def->move.unk_1D.b2) {
        mask |= 8;
    }
    pp = found;
    for (i = 0; i < 4; i++, e++) {
        m = flags(e);
        pp[i] = 0;
        if (m & mask) {
            res = 1;
            if (e->unk_D_3 == 0) {
                if (mode == 2) {
                    pp[i] = e;
                    any = res;
                }
            } else {
                pp[i] = e;
                any = res;
            }
        }
    }
    if (!any) {
        return res;
    }
    {
        s32 k2;
        FxEvent *q2;
        FxHitRule **p2;
        s32 j2;
        FxEmitter *r2;

        p2 = pp;
        for (j2 = 0; j2 < 4; j2++, p2++) {
            if (*p2) {
                r2 = (FxEmitter *)*(s8 **)((s32)o + 0x90);
                r2 = *(FxEmitter **)((s32)r2 + (*(u16 *)((s32)o + 0x94) << 2) + 0x210);
                q2 = (FxEvent *)((r2->b1 ? 4 : 0) * 16 +
                                 (r2->x6 * 12 + (r2->x5 * 4 + ((s32)((u8 *)(r2->mod_count * 20) +
                                                                      (s32)r2)))) +
                                 0x108);
                Fx_GetWorldMatrix(o, &M);
                sceVu0CopyVector(&M.m[3], &hit->s.a);
                M.m[3].w = 1.0f;
                for (k2 = 0; k2 < 4; k2++, q2++) {
                    if (q2->rule == j2) {
                        Attack_HandleSfxEvent(o, 4, q2, &M, a, 0, a2);
                    }
                }
            }
        }
    }
    if (mode == 2) {
        res = 0;
        for (j = 0; j < 4; j++, pp++) {
            FxHitRule *f = *pp;

            if (!(f != 0) == 0) {
                if (f->chance == 0.0f) {
                    break;
                }
                /* One || expression: its short-circuit branch is what goes
                 * straight to the loop exit, and the second compare keeps
                 * its local `bc1t .+2`. Two statements (res = a; if (res)
                 * break; res = b;) send the second bc1t to the exit. */
                res = 100.0f <= f->chance ||
                      100.0f * (1.5259022e-05f * (f32)((u32)Rand_Next() & 0xFFFF)) < f->chance;
                break;
            }
        }
        rec = ((FxEmitter **)(*(s8 **)((s32)o + 0x90) + 0x210))[*(u16 *)((s32)o + 0x94)];
        n4 = rec->b1 ? 4 : 0;
        n4 <<= 4;
        n4 += rec->x6 * 12 + (rec->x5 * 4 + ((s32)((u8 *)(rec->mod_count * 20) + (s32)rec)));
        q = (FxEvent *)(n4 + 0x108);
        Fx_GetWorldMatrix(o, &M2);
        sceVu0CopyVector(&M2.m[3], &hit->s.a);
        M2.m[3].w = 1.0f;
        for (k = 0; k < 4; k++, q++) {
            if (q->rule == j) {
                Attack_HandleSfxEvent(o, (u8)(res ? 5 : 6), q, &M2, a, 0, a2);
            }
        }
    }
    return res;
}
