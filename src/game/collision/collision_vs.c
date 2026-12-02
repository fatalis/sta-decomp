#include "game/collision.h"
#include "game/math.h"
#include "game/collision_mesh.h"
#include "game/data.h"
#include "sdk/libvu0.h"

typedef struct {
    Vec a;
    Vec b;
    u8 p20[0x20];
} Res;

s32 Coll_TestTriangle(void *, void *, void *, void *, void *, s32, s32);

s32 Coll_RayVsMesh(CollHit *out, s32 *h, s32 base, CollSegment *ray, Mtx *m, u8 mask, u8 flag) {
    u16 *cnt;
    CollBounds *bx;
    CollMeshStrip *it;
    s32 j;
    CollMeshVertex *t;
    s32 i;
    u8 *e;
    u16 *q0;
    CollBounds *q8;
    u32 k;
    u8 *q4;
    s32 ret;
    s32 c0;
    f32 best;
    Mtx M;
    Vec D;
    Vec C;
    Vec S[2];
    Res res;
    Vec tri[3];
    Vec *v;

    ret = 0;
    if (h[MESH_COUNTS] == 0) {
        return 0;
    }
    if (h[MESH_BOUNDS] == 0) {
        return 0;
    }
    q0 = (u16 *)(base + h[MESH_COUNTS]);
    q8 = (CollBounds *)(base + h[MESH_BOUNDS]);
    q4 = (u8 *)(base + h[MESH_VERTICES]);
    sceVu0CopyVector(&S[0], ray->p);
    S[0].w = 1.0f;
    sceVu0ScaleVector(&S[1], ray->d, ray->d[3]);
    sceVu0AddVector(&S[1], &S[1], &S[0]);
    S[1].w = 1.0f;
    sceVu0InversMatrix(&M, m);
    sceVu0ApplyMatrix(&C, &M, &S[0]);
    sceVu0ApplyMatrix(&D, &M, &S[1]);
    best = 1.0f;
    if (!(ray->d[3] <= 0.0f)) {
        best += ray->p[3] / ray->d[3];
    }
    cnt = q0;
    for (k = 0; k < 8; h++, q8++, k++) {
        if (!((1 << k) & mask)) {
            continue;
        }
        if (!h[MESH_STRIP_OFFSETS]) {
            continue;
        }
        if (!h[MESH_STRIP_BOUNDS]) {
            continue;
        }
        if (flag && !Coll_RayVsAabb(&C, &D, ray->p[3], &q8[1])) {
            continue;
        }
        it = (CollMeshStrip *)(base + h[MESH_STRIP_OFFSETS]);
        bx = (CollBounds *)(base + h[MESH_STRIP_BOUNDS]);
        for (j = 0; j < cnt[k]; j++, it++, bx++) {
            c0 = 0;
            if (game_settings.only_strip != -1 && j != game_settings.only_strip) {
                continue;
            }
            if (flag && !Coll_RayVsAabb(&C, &D, ray->p[3], bx)) {
                continue;
            }
            e = q4 + it->vertexOffset;
            t = (CollMeshVertex *)(e + 0x20);
            if (e[0xC] & 1) {
                c0 = 1;
            }
            sceVu0CopyVector(&tri[0], e);
            tri[0].w = 1.0f;
            sceVu0CopyVector(&tri[1], e + 0x10);
            tri[1].w = 1.0f;
            sceVu0ApplyMatrix(&tri[0], m, &tri[0]);
            sceVu0ApplyMatrix(&tri[1], m, &tri[1]);
            for (i = 0; i < it->vertexCount - 2; i++, t++) {
                v = &tri[(i + 2) % 3];
                sceVu0CopyVector(v, t);
                v->w = 1.0f;
                sceVu0ApplyMatrix(v, m, v);
                if (game_settings.only_triangle != -1 && i != game_settings.only_triangle) {
                    continue;
                }
                if (Coll_TestTriangle((void *)(&res), (void *)(ray), (void *)(tri), (void *)(t),
                            (void *)(m), i, c0) &&
                        res.a.w < best) {
                    best = res.a.w;
                    sceVu0CopyVector(out->contact[0], &res.a);
                    sceVu0CopyVector(out->contact[1], &res.b);
                    out->group_counts = q0;
                    ret = 1;
                    out->strip = it;
                    out->vertex = t;
                    out->state = 0;
                    out->entry = 0;
                }
            }
        }
    }
    return ret;
}

s32 Coll_CapsuleVsMesh(CollHit *out, CollMeshOffsets lst, u8 *base, CollisionVector o1,
        CollisionVector o2, Mtx *m, u8 mask, u8 flag) {
    Mtx m250;
    Mtx m210;
    Vec CD[2];
    Vec S[2];
    Vec hit[4];
    Vec t[3];
    Vec v150;
    s32 x29C;
    u16 *cnt;
    s8 *s4;
    CollBounds *s6;
    s32 j;
    s8 *s2;
    s32 k;
    Vec *s0;
    u16 *h;
    CollBounds *q;
    u32 i;
    u8 *r;
    s32 ret;
    s32 f2;
    s32 msk;

    ret = 0;
    if (lst[MESH_COUNTS] == 0) {
        return 0;
    }
    if (lst[MESH_BOUNDS] == 0) {
        return 0;
    }
    h = (u16 *)(base + lst[MESH_COUNTS]);
    q = (CollBounds *)(base + lst[MESH_BOUNDS]);
    r = base + lst[MESH_VERTICES];
    sceVu0CopyVector(&S[0], o1);
    S[0].w = 1.0f;
    sceVu0CopyVector(&S[1], o2);
    S[1].w = 1.0f;
    sceVu0InversMatrix(&m250, m);
    sceVu0ApplyMatrix(&CD[0], &m250, &S[0]);
    sceVu0ApplyMatrix(&CD[1], &m250, &S[1]);
    sceVu0CopyMatrix(&m210, m);
    sceVu0CopyVector(&m210.m[3], &zero_vec_003139A0);
    cnt = h;
    msk = mask;
    for (i = 0; i < 8; i++) {
        if (((1 << i) & msk) && lst[MESH_STRIP_OFFSETS] != 0 && lst[MESH_STRIP_BOUNDS] != 0) {
            if (!flag || Coll_RayVsAabb(&CD[0], &CD[1], 0.0f, &q[1])) {
                s4 = (s8 *)(base + lst[MESH_STRIP_OFFSETS]);
                s6 = (CollBounds *)(base + lst[MESH_STRIP_BOUNDS]);
                for (j = 0; j < *cnt; j++) {
                    f2 = 0;
                    if (game_settings.only_strip == -1 || j == game_settings.only_strip) {
                        if (!flag || Coll_RayVsAabb(&CD[0], &CD[1], 0.0f, s6)) {
                            s0 = (Vec *)(r + *(s32 *)(s4 + 4));
                            s2 = (s8 *)s0 + 0x20;
                            if (*((u8 *)s0 + 0xC) & 1) {
                                f2 = 1;
                            }
                            sceVu0CopyVector(&t[0], s0);
                            t[0].w = 1.0f;
                            sceVu0CopyVector(&t[1], (s8 *)s0 + 0x10);
                            t[1].w = 1.0f;
                            sceVu0ApplyMatrix(&t[0], m, &t[0]);
                            sceVu0ApplyMatrix(&t[1], m, &t[1]);
                            for (k = 0; k < *(u16 *)s4 - 2; k++) {
                                s0 = &t[(k + 2) % 3];
                                sceVu0CopyVector(s0, s2);
                                s0->w = 1.0f;
                                sceVu0ApplyMatrix(s0, m, s0);
                                if (game_settings.only_triangle == -1 ||
                                        k == game_settings.only_triangle) {
                                    sceVu0ApplyMatrix(&v150, &m210, s2 + 0x10);
                                    sceVu0Normalize(&v150, &v150);
                                    v150.w = 0.0f;
                                    if (Coll_SweptVsTriangle((Vec *)(&hit[0]), (Vec *)(&S[0]),
                                                (Vec *)(&S[1]), (Vec *)(t), (Vec *)(&v150), k, f2,
                                                (f32 *)(&x29C))) {
                                        sceVu0CopyVector(&S[1], &hit[0]);
                                        S[1].w = 1.0f;
                                        sceVu0CopyVector(out->contact[0], &hit[0]);
                                        sceVu0CopyVector(out->contact[1], &hit[1]);
                                        out->group_counts = h;
                                        ret = 1;
                                        out->strip = (CollMeshStrip *)s4;
                                        out->vertex = (CollMeshVertex *)s2;
                                        out->state = NULL;
                                        out->entry = NULL;
                                    }
                                }
                                s2 += 0x30;
                            }
                        }
                    }
                    s4 += 0x20;
                    s6++;
                }
            }
        }
        lst++;
        q++;
        cnt++;
    }
    sceVu0CopyVector(o1, &S[0]);
    sceVu0CopyVector(o2, &S[1]);
    return ret;
}
