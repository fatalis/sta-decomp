#include "game/collision.h"
#include "game/collision_mesh.h"
#include "game/gfx.h"
#include "game/mdl.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"

/* What Coll_CapsuleVsRay found for a triangle's three edges: 2 is no hit. */
typedef struct {
    f32 v[3];
} EdgeDists;

static s32 Coll_TestCellTriangles(CollHit *h, MdlInst *inst, CollSegment *ray, s32 a3, s32 *cnt,
        s32 max, CollHit **cur, Vec *out, Vec *out1, Vec *tri, CollMeshGroups *groups,
        CollMeshStrip *strip, CollMeshVertex *vertex, Mtx *m, f32 *best, s32 idx, s32 flag,
        s32 part);

static inline s32 inr(Vec *c, f32 r) {
    r *= r;
    return sceVu0InnerProduct(c, c) <= r;
}

void Coll_QueryMapCells(CollHit *o, MdlInst *a, CollSegment *ray, u8 mask, s32 mode, s32 *pcnt,
        s32 x6, CollHit *x7, MapObjArea *area, s32 skip) {
    Vec X;
    Vec Y;
    Mtx M;
    Vec T[3];
    Vec C;
    Vec B;
    f32 best;
    MdlRes *h;
    s32 base;
    u32 k;
    MdlHitGroup *tbl;
    CollMeshGroups *q;
    u8 *base2;
    s32 j;
    MdlFrame *s;
    MapPartState *sl;
    u32 idx;
    MdlHitGroup *g;
    s32 i;
    u8 *e;
    s32 c0;
    s32 t;
    CollMeshStrip *it;
    CollMeshVertex *tp;
    Vec *v;
    f32 lim;
    s32 ok;
    f32 r;

    h = *a->res;
    if (pcnt) {
        *pcnt = 0;
    }
    best = r = 1.0f + ray->p[3] / ray->d[3];
    memset(o, 0, sizeof(CollHit));
    base = (s32)h->file->addr;
    tbl = (MdlHitGroup *)((u8 *)((s32)h + 0x40) + h->mesh_count * 16 + h->motion_count * 8 +
                          h->track_count * 4);
    for (k = 0; k < 8; k++) {
        if (!((1 << k) & mask)) {
            continue;
        }
        for (j = skip != 0; j < a->bone_count; j++) {
            s = (MdlFrame *)((s32)a->data +
                             sfx_all_sbss_00201F2C * (a->bone_count * 0x140 + 0x200));
            if (area) {
                sl = &area->part_states[j];
                if (!sl->flags.f.b0) {
                    continue;
                }
                if (sl->flags.f.b1) {
                    continue;
                }
            }
            idx = (s->bones + 1)[j].coll_mesh;
            if (idx == 0xFF) {
                continue;
            }
            if (idx >= h->hitg_count) {
                continue;
            }
            sceVu0CopyMatrix(&M, &s->bones[j + 1].m);
            g = &tbl[idx];
            if (!g->hitg_offset) {
                continue;
            }
            if (!g->hitg_offsets[k]) {
                continue;
            }
            q = (CollMeshGroups *)(base + g->hitg_offset);
            it = (CollMeshStrip *)(base + g->hitg_offsets[k]);
            base2 = (u8 *)(base + g->unk_4);
            sceVu0CopyVector(&C, &((CollMeshGroups *)q)->spheres[k]);
            C.w = 1.0f;
            sceVu0ApplyMatrix(&C, &M, &C);
            sceVu0SubVector(&C, ray->p, &C);
            if ((ok = inr(&C, q->spheres[k].w + (ray->d[3] + ray->p[3]))) == 0) {
                continue;
            }
            for (i = 0; i < q->strip_counts[k]; i++, it++) {
                c0 = 0;
                sceVu0CopyVector(&B, &it->sphere);
                B.w = 1.0f;
                sceVu0ApplyMatrix(&B, &M, &B);
                sceVu0SubVector(&B, ray->p, &B);
                if ((ok = inr(&B, it->sphere.w + (ray->d[3] + ray->p[3]))) == 0) {
                    continue;
                }
                if (game_settings.only_strip != -1 && i != game_settings.only_strip) {
                    continue;
                }
                e = base2 + it->vertex_offset;
                if (e[0xC] & 1) {
                    c0 = 1;
                }
                tp = (CollMeshVertex *)(e + 0x20);
                sceVu0CopyVector(&T[0], e);
                T[0].w = 1.0f;
                sceVu0CopyVector(&T[1], e + 0x10);
                T[1].w = 1.0f;
                sceVu0ApplyMatrix(&T[0], &M, &T[0]);
                sceVu0ApplyMatrix(&T[1], &M, &T[1]);
                for (t = 0; t < it->vertex_count - 2; t++, tp++) {
                    v = &T[(t + 2) % 3];
                    sceVu0CopyVector(v, tp);
                    v->w = 1.0f;
                    sceVu0ApplyMatrix(v, &M, v);
                    if (game_settings.only_triangle != -1 && t != game_settings.only_triangle) {
                        continue;
                    }
                    if (Coll_TestCellTriangles(o, a, ray, mode, pcnt, x6, &x7, &X, &Y, T, q, it, tp,
                                &M, &best, t, c0, j) == 1) {
                        goto out;
                    }
                }
            }
        }
        if (mode == 1 && best < 1.0f) {
            goto out;
        }
    }
out:
    if (best < r) {
        sceVu0CopyVector(o->contact[0], &X);
        sceVu0CopyVector(o->contact[1], &Y);
    }
}

EdgeDists coll_test_triangle_dists_init = { 2.0f, 2.0f, 2.0f };
EdgeDists coll_test_cell_dists_init = { 2.0f, 2.0f, 2.0f };

static s32 Coll_TestCellTriangles(CollHit *h, MdlInst *inst, CollSegment *ray, s32 a3, s32 *cnt,
        s32 max, CollHit **cur, Vec *out, Vec *out1, Vec *tri, CollMeshGroups *groups,
        CollMeshStrip *strip, CollMeshVertex *vertex, Mtx *m, f32 *best, s32 idx, s32 flag,
        s32 part) {
    Vec P;
    Vec D;
    Vec Q;
    Vec E[3];
    Vec G[3];
    Vec R[3];
    Vec S[3];
    EdgeDists d;
    f32 tA;
    f32 tB;
    f32 sum;
    f32 r;
    s32 k;
    Vec *b;
    Vec *c;
    Vec *a;

    sum = 0.0f;
    tA = 0.0f;
    a = &tri[idx % 3];
    b = &tri[(idx + 1) % 3];
    sceVu0SubVector(&E[0], b, a);
    c = &tri[(idx + 2) % 3];
    sceVu0SubVector(&E[1], c, b);
    sceVu0SubVector(&E[2], a, c);
    sceVu0CopyVector(&P, &vertex->unk_20);
    P.w = 1.0f;
    sceVu0ApplyMatrix(&P, m, &P);
    P.w = vertex->unk_20.w;
    sceVu0CopyVector(&D, &vertex->normal);
    D.w = 0.0f;
    sceVu0ApplyMatrix(&D, m, &D);
    if (flag && !(sceVu0InnerProduct(&D, ray->d) <= sum)) {
        sceVu0ScaleVector(&D, &D, -1.0f);
    }
    D.w = vertex->normal.w;
    if (!Coll_SphereVsPlane(ray, &P, &D, &Q, &tA, &tB)) {
        return 0;
    }
    sceVu0SubVector(&G[0], &tri[0], &Q);
    sceVu0SubVector(&G[2], &tri[1], &Q);
    sceVu0SubVector(&G[1], &tri[2], &Q);
    G[0].w = 0.0f;
    G[1].w = 0.0f;
    G[2].w = 0.0f;
    sceVu0Normalize(&G[0], &G[0]);
    sceVu0Normalize(&G[1], &G[1]);
    sceVu0Normalize(&G[2], &G[2]);
    sum += sceVu0InnerProduct(&G[0], &G[1]);
    sum += sceVu0InnerProduct(&G[1], &G[2]);
    sum += sceVu0InnerProduct(&G[2], &G[0]);
    if (sum < -1.0f) {
        if (tA < *best) {
            *best = tA;
        }
        sceVu0CopyVector(out, &Q);
        sceVu0CopyVector(out1, &D);
        out->w = tA;
        out1->w = tB;
        h->model = *inst->res;
        h->group_counts = groups->strip_counts;
        h->strip = strip;
        h->vertex = vertex;
        h->part = part;
        vertex->hit_frame = frame_counter - 1;
        if (a3 < -1 && *cur && *cnt < max) {
            (*cnt)++;
            (*cur)->model = *inst->res;
            sceVu0CopyVector((*cur)->contact[0], out);
            sceVu0CopyVector((*cur)->contact[1], out1);
            (*cur)->group_counts = groups->strip_counts;
            (*cur)->strip = strip;
            (*cur)->vertex = vertex;
            (*cur)->part = part;
            (*cur)++;
        }
        if (a3 == 0 && *best < 1.0f) {
            return 1;
        }
    } else {
        d = coll_test_cell_dists_init;
        sum = 2.0f;
        k = -1;
        Coll_CapsuleVsRay(ray, a, &E[0], &R[0], &S[0], &d.v[0]);
        Coll_CapsuleVsRay(ray, b, &E[1], &R[1], &S[1], &d.v[1]);
        Coll_CapsuleVsRay(ray, c, &E[2], &R[2], &S[2], &d.v[2]);
        if (d.v[0] < 2.0f) {
            sum = d.v[0];
            k = 0;
        }
        if (d.v[1] < sum) {
            sum = d.v[1];
            k = 1;
        }
        if (d.v[2] < sum) {
            sum = d.v[2];
            k = 2;
        }
        if (k != -1) {
            if (!(a3 < -1) && !(sum <= *best)) {
                return 0;
            }
            *best = sum;
            sceVu0CopyVector(out, &R[k]);
            sceVu0CopyVector(out1, &S[k]);
            r = ray->p[3] - sqrtf(sceVu0InnerProduct(out1, out1));
            if (r < 0.0f) {
                r = 0.0f;
            }
            sceVu0Normalize(out1, out1);
            out->w = sum;
            out1->w = r;
            h->model = *inst->res;
            h->group_counts = groups->strip_counts;
            h->strip = strip;
            h->vertex = vertex;
            h->part = part;
            vertex->hit_frame = frame_counter - 1;
            if (a3 < -1 && *cur && *cnt < max) {
                (*cnt)++;
                sceVu0CopyVector((*cur)->contact[0], out);
                sceVu0CopyVector((*cur)->contact[1], out1);
                (*cur)->model = *inst->res;
                (*cur)->group_counts = groups->strip_counts;
                (*cur)->strip = strip;
                (*cur)->vertex = vertex;
                (*cur)->part = part;
                (*cur)++;
            }
            if (a3 == 0 && *best < 1.0f) {
                return 1;
            }
        }
    }
    return 0;
}

s32 Coll_TestTriangle(CollHit *hit, CollSegment *ray, Vec *tri, CollMeshVertex *vertex, Mtx *m,
        s32 idx, s32 flag) {
    Vec P;
    Vec D;
    Vec Q;
    Vec E[3];
    Vec R[3];
    Vec S[3];
    EdgeDists d;
    f32 tA;
    f32 tB;
    f32 best;
    s32 k;
    Vec *b;
    Vec *a;
    Vec *c;

    tA = 0.0f;
    sceVu0CopyVector(&P, &vertex->unk_20);
    P.w = 1.0f;
    sceVu0ApplyMatrix(&P, m, &P);
    P.w = vertex->unk_20.w;
    sceVu0CopyVector(&D, &vertex->normal);
    D.w = 0.0f;
    sceVu0ApplyMatrix(&D, m, &D);
    if (flag && !(sceVu0InnerProduct(&D, ray->d) <= 0.0f)) {
        sceVu0ScaleVector(&D, &D, -1.0f);
    }
    D.w = vertex->normal.w;
    if (!Coll_SphereVsPlane(ray, &P, &D, &Q, &tA, &tB)) {
        return 0;
    }
    sceVu0SubVector(&E[0], &tri[0], &Q);
    sceVu0SubVector(&E[2], &tri[1], &Q);
    sceVu0SubVector(&E[1], &tri[2], &Q);
    E[0].w = 0.0f;
    E[1].w = 0.0f;
    E[2].w = 0.0f;
    sceVu0Normalize(&E[0], &E[0]);
    sceVu0Normalize(&E[1], &E[1]);
    sceVu0Normalize(&E[2], &E[2]);
    best = sceVu0InnerProduct(&E[0], &E[1]);
    best += sceVu0InnerProduct(&E[1], &E[2]);
    best += sceVu0InnerProduct(&E[2], &E[0]);
    if (best < -1.0f) {
        sceVu0CopyVector(hit->contact[0], &Q);
        hit->contact[0][3] = tA;
        sceVu0CopyVector(hit->contact[1], &D);
        hit->contact[1][3] = tB;
        vertex->hit_frame = frame_counter - 1;
        return 1;
    }
    d = coll_test_triangle_dists_init;
    k = -1;
    best = 2.0f;
    a = &tri[idx % 3];
    b = &tri[(idx + 1) % 3];
    sceVu0SubVector(&E[0], b, a);
    c = &tri[(idx + 2) % 3];
    sceVu0SubVector(&E[1], c, b);
    sceVu0SubVector(&E[2], a, c);
    Coll_CapsuleVsRay(ray, a, &E[0], &R[0], &S[0], &d.v[0]);
    Coll_CapsuleVsRay(ray, b, &E[1], &R[1], &S[1], &d.v[1]);
    Coll_CapsuleVsRay(ray, c, &E[2], &R[2], &S[2], &d.v[2]);
    if (d.v[0] < 2.0f) {
        best = d.v[0];
        k = 0;
    }
    if (d.v[1] < best) {
        best = d.v[1];
        k = 1;
    }
    if (d.v[2] < best) {
        best = d.v[2];
        k = 2;
    }
    if (k == -1) {
        return 0;
    }
    sceVu0CopyVector(hit->contact[0], &R[k]);
    hit->contact[0][3] = best;
    sceVu0CopyVector(hit->contact[1], &S[k]);
    best = ray->p[3] - sqrtf(sceVu0InnerProduct(hit->contact[1], hit->contact[1]));
    if (best < 0.0f) {
        best = 0.0f;
    }
    sceVu0Normalize(hit->contact[1], hit->contact[1]);
    hit->contact[1][3] = best;
    vertex->hit_frame = frame_counter - 1;
    return 1;
}
