#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/player.h"

static inline FxEmitter *getH(FxInstance **pb, u16 *pi) {
    return (*pb)->emitters[*pi];
}

/* Same entry, fetched base first and updated in place: inside the loop retail
 * adds base + index (addu base,idx), outside it index + base. */
static inline FxEmitter *getHBase(FxInstance **pb, u16 *pi) {
    FxEmitter *h = (FxEmitter *)*pb;

    h = *(FxEmitter **)((s32)h + (*pi << 2) + 0x210);
    return h;
}

static inline FxHitRule *getB(FxEmitter *h) {
    return (FxHitRule *)(h->x6 * 12 + (h->x5 * 4 + (u32)((u8 *)(h->mod_count * 20) + (s32)h)) +
                         0x108);
}

static inline FxEvent *getE(FxEmitter *h) {
    return (FxEvent *)((h->b1 ? 4 : 0) * 16 +
                       (h->x6 * 12 + (h->x5 * 4 + (u32)((u8 *)(h->mod_count * 20) + (s32)h))) +
                       0x108);
}

static inline void run(FxParticle *a0, CollHit *a1, FxInstance **pb, u16 *pi, s32 id, s32 i) {
    s32 j;
    FxEvent *e;
    Mtx M;
    FxEmitter *h;
    s32 n;

    /* The event address is accumulated in n (flag term first, shifted in
     * place): that is what loads f7 first and builds the 4 after the entry
     * load. The single-expression getE() gives the in-loop order instead. */
    h = getH(pb, pi);
    n = h->b1 ? 4 : 0;
    n <<= 4;
    n += h->x6 * 12 + (h->x5 * 4 + (u32)((u8 *)(h->mod_count * 20) + (s32)h));
    e = (FxEvent *)(n + 0x108);
    for (j = 0; j < 4; j++, e++) {
        if (e->rule == i) {
            Fx_GetWorldMatrix(a0, &M);
            sceVu0CopyVector(&M.m[3], a1->contact[0]);
            M.m[3].w = 1.0f;
            Attack_HandleSfxEvent(a0, id, e, &M, 0, a1, 0);
        }
    }
}

s32 Attack_Ricochet(FxParticle *a0, CollHit *a1) {
    Vec U;
    Vec X;
    Vec W;
    Vec Y;
    Mtx M1;
    s32 i;
    s32 r;
    FxHitRule *b;
    s32 j;
    FxEvent *e;
    u8 m;
    f32 k;
    f32 d;
    FxInstance **pb;
    u16 *pi;

    pi = &a0->node;
    pb = &a0->inst;
    r = 0;
    b = getB(getH(pb, pi));
    for (i = 0; i < 4; i++, b++) {
        if (b->flags == 0) {
            continue;
        }
        m = 0;
        if (b->kind_1) {
            m |= 2;
        }
        if (b->kind_2) {
            m |= 4;
        }
        if (b->kind_3) {
            m |= 8;
        }
        if (b->kind_4) {
            m |= 0x10;
        }
        if (b->kind_5) {
            m |= 0x20;
        }
        if (b->kind_6) {
            m |= 0x40;
        }
        if (b->kind_7) {
            m |= 0x80;
        }
        if (!((1 << a1->vertex->unk_0D_0) & m)) {
            continue;
        }
        e = getE(getHBase(pb, pi));
        for (j = 0; j < 4; j++, e++) {
            if (e->rule == i) {
                Fx_GetWorldMatrix(a0, &M1);
                sceVu0CopyVector(&M1.m[3], a1->contact[0]);
                M1.m[3].w = 1.0f;
                Attack_HandleSfxEvent(a0, 4, e, &M1, 0, a1, 0);
            }
        }
        if (b->chance != 0.0f) {
            if (!(b->chance < 100.0f)) {
                r = 1;
            } else if (!(b->chance <= 100.0f * (1.5259022e-05f * (f32)(u32)(u16)Rand_Next()))) {
                r = 1;
            }
            if (r) {
                break;
            }
        }
        if (0.0f < b->bounce) {
            k = 0.01f * b->bounce;
            sceVu0ScaleVector(&U, a1->contact[1], a1->contact[1][3] * (1.0f + k));
            U.w = 0.0f;
            sceVu0AddVector(&a0->pos, &U, &a0->pos);
            a0->pos.w = 1.0f;
            d = sqrtf(sceVu0InnerProduct(&a0->vel, &a0->vel));
            sceVu0ScaleVector(&W, &a0->vel, -1.0f);
            sceVu0Normalize(&W, &W);
            X.x = a1->vertex->normal.x;
            X.y = a1->vertex->normal.y;
            X.z = a1->vertex->normal.z;
            X.w = 0.0f;
            Vec_Reflect(&X, &W, &Y);
            sceVu0ScaleVector(&a0->vel, &Y, d * k);
        }
    }
    if (r) {
        run(a0, a1, pb, pi, 5, i);
    } else {
        run(a0, a1, pb, pi, 6, i);
    }
    return r;
}
