#include "m2c.h"
#include "game/collision_mesh.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/script.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/model.h"
#include "game/math.h"

typedef struct {
    s32 v;
    u8 pad[0x4C];
} T;

typedef struct {
    s32 pad[3];
    T *tbl;
    s32 pad2[4];
} L;

typedef struct {
    u8 pad[0x1C];
    u16 x1C;
} X;

typedef struct {
    X *x;
} Y;

typedef struct {
    Y *y;
} Mdl;

s32 Event_CheckTrigger(Q_Event_FindEnemyByMotion *);
void Coll_QueryMapCells(CollHit *, Mdl *, s32, u8, s32, s32 *, s32, CollHit *, MapObjArea *, s32);
s32 Coll_RayVsModel(CollHit *, s32 *, Q2 *, void *, MapObjArea *, s32);

static inline s32 send(
        MapObjMsg *msg, s32 a2, s32 k, s32 id, s32 idx, Vec *q, f32 yaw, f32 b, f32 a, s32 fl) {
    if (D_00222A52[0].f.b4) {
        return 0;
    }
    msg->type = a2;
    msg->a = k;
    msg->b = id;
    msg->c = idx;
    msg->x = q->x;
    msg->y = q->y;
    msg->z = q->z;
    msg->w = q->w;
    msg->f = fl;
    msg->p = b;
    msg->h = yaw;
    msg->r = a;
    return Event_CheckTrigger(msg);
}

s32 MapObj_CheckActivate(MapObjArea *o, s32 idx, s32 a2) {
    Vec p;
    Vec m[4];
    Vec q;
    MapObjMsg msg;
    s32 k;
    MapObjState *e;
    ActorCtl *s;
    f32 t, yaw, a, b;
    s32 fl;
    s32 r;
    s32 id;
    MapObjEntry *c = &o->entries[idx];

    e = &o->states[idx];
    k = c->id % 100;
    if (k != 0) {
        s = &player_sbss_002022E4->body->ctl;
        sceVu0CopyVector(&p, &s->pos);
        t = PI + s->body->rot.y;
        yaw = 180.0f * ((t - TWO_PI * (s32)(INV_TWO_PI * t)) + (t < 0.0f ? TWO_PI : 0.0f) - PI) /
              PI;
        sceVu0CopyMatrix(m, (s8 *)Mdl_GetFrameData(e->model) + 0x200);
        sceVu0SubVector(&q, &m[3], &p);
        {
            f32 d = sqrtf(sceVu0InnerProduct(&q, &q));

            q.w = d;
        }
        a = 180.0f * atan2f(-q.x, -q.z) / PI;
        b = 180.0f * atan2f(m[2].x, m[2].z) / PI;
        fl = (map_command_bss_00317238[0] & 0x2000) != 0;
        r = send(&msg, a2, k, o->id, idx, &q, yaw, b, a, fl);
    } else {
        r = 0;
    }
    return r;
}

MapObjEntry *MapObj_GetSection(MapObjArea *area, CollHit *hit, MapObjState **state) {
    MapObjEntry *entry;

    entry = hit->entry;
    if (entry == NULL) {
        return NULL;
    }
    if (hit->object != area) {
        return NULL;
    }
    if (state != NULL) {
        *state = hit->state;
    }
    return entry;
}

MapPart *MapObj_FindCollider(MapObjArea *arg0, CollHit *arg1) {
    L l;
    MapPart *r = NULL;
    MdlRes *o;
    u16 *t;
    s32 base;
    s32 idx;
    MapPart *e;

    if (arg1->group_counts == 0) {
        return NULL;
    }
    o = *arg0->res;
    if (arg1->model != o) {
        return NULL;
    }
    base = *o->base_w;
    Mdl_GetSectionPtrs(o, &l);
    idx = arg1->part;
    if (idx != -1) {
        e = (MapPart *)((u8 *)(idx * sizeof(MapPart)) + (s32)arg0->parts);
        t = (u16 *)(base + l.tbl[e->coll_mesh].v);
        if (t == arg1->group_counts) {
            r = e;
        }
    }
    return r;
}

void MapObj_QueryColliders(
        MapObjArea *o, CollHit *t, s32 a2, u8 a3, s32 t0, s32 *out, s32 n, CollHit *ents) {
    s32 j;
    s32 cnt;
    s32 got;
    CollHit buf;
    s32 i;
    MapObjState *e;
    MapObjEntry *c;
    MapObjNode *d;
    Mdl **pp;
    X *x;

    cnt = 0;
    if (o->flags.f.b0) {
        Coll_QueryMapCells(t, (Mdl *)*o->part_states->model, a2, a3, t0, &cnt, n, ents, o, 0);
        for (j = 0; j < n; j++) {
            ents[j].object = o;
        }
        t->object = o;
        if (t0 >= 0 && cnt != 0) {
            if (out) {
                *out = cnt;
            }
            return;
        }
        if (!D_00222A52[0].f.b4) {
            for (i = 0; i < o->entry_count; i++) {
                e = &o->states[i];
                c = &o->entries[i];
                d = &o->nodes[c->node_index];
                if (!(e->status) && !e->b20 && e->b19) {
                    pp = e->model;
                    x = **(X ***)*pp;
                    got = 0;
                    if (x->x1C) {
                        if (t->group_counts) {
                            Coll_QueryMapCells(&buf, *pp, a2, a3, t0, &got, n - cnt, &ents[cnt], 0,
                                    d->draw_mode.blend.skip_mesh_0);
                        } else {
                            Coll_QueryMapCells(t, *pp, a2, a3, t0, &got, n - cnt, &ents[cnt], 0,
                                    d->draw_mode.blend.skip_mesh_0);
                            if (t->group_counts) {
                                t->object = o;
                                t->state = e;
                                t->entry = c;
                            }
                        }
                        for (j = 0; j < got; j++) {
                            (&ents[cnt])[j].object = o;
                            (&ents[cnt])[j].entry = c;
                            (&ents[cnt])[j].state = e;
                        }
                        cnt += got;
                    }
                }
            }
        }
        if (out) {
            *out = cnt;
        }
    }
}

void MapColl_ClampIndex(MapObjArea *a, CollHit *b, CollSegment *c, u8 d, s32 e) {
    if (e < -1) {
        e = -1;
    }
    MapObj_QueryColliders(a, b, (s32)c, d, e, NULL, 0, NULL);
}

s32 MapColl_RayVsObjects(MapObjArea *o, CollHit *h, Q2 *src, void *a3, s32 flags) {
    Q2 buf;
    s32 i;
    MapObjState *e;
    MapObjEntry *s;
    MapObjNode *t;
    u8 f;

    if (o == NULL) {
        return 0;
    }
    if (h == NULL) {
        return 0;
    }
    if (src == NULL) {
        return 0;
    }
    if (a3 == NULL) {
        return 0;
    }
    if (flags == 0) {
        return 0;
    }
    if (!(o->flags.b & 1)) {
        return 0;
    }
    buf = *src;
    f = flags;
    if (f & 1) {
        if (Coll_RayVsModel(h, (s32 *)*o->part_states->model, &buf, a3, o, 0)) {
            sceVu0CopyVector(&buf.v[1], h);
            h->object = o;
            if (f & 4) {
                return 1;
            }
        }
    }
    if (!(f & 2)) {
        return (s32)h->group_counts;
    }
    if (D_00222A52[0].f.b4) {
        return (s32)h->group_counts;
    }
    for (i = 0; i < o->entry_count; i++) {
        e = &o->states[i];
        s = &o->entries[i];
        t = &o->nodes[s->node_index];
        if (e->status) {
            continue;
        }
        if (e->b20) {
            continue;
        }
        if (!e->b19) {
            continue;
        }
        if (Coll_RayVsModel(h, *e->model, &buf, a3, 0, t->draw_mode.blend.skip_mesh_0)) {
            sceVu0CopyVector(&buf.v[1], h);
            h->object = o;
            h->state = e;
            h->entry = s;
            if (f & 4) {
                return 1;
            }
        }
    }
    return (s32)h->group_counts;
}

s32 MapColl_RayCast(MapObjArea *o, CollHit *out, CollSegment *ray, u16 idx, u8 f1, u8 f2) {
    CollHit buf;
    MapObjNode *g;
    MapObjState *s3;
    MdlRes *c;
    s32 i;
    s32 found;
    s8 *v;
    MapObjEntry *e;
    MdlInst *h;
    CollMeshOffsets *tbl;
    s32 a2;
    s32 *ent;
    u32 k;
    f32 best;

    found = 0;
    if (D_00222A52[0].f.b4) {
        return 0;
    }
    if (!f1 || o == NULL) {
        return 0;
    }
    if (o->flags.f.b1 || !o->flags.f.b0) {
        return 0;
    }
    if (idx >= o->entry_count) {
        return 0;
    }
    e = &o->entries[idx];
    s3 = &o->states[idx];
    g = &o->nodes[e->node_index];
    if (!g->flags.f.b6) {
        return 0;
    }
    if ((s3->status) || s3->b20 || !s3->b19) {
        return 0;
    }
    if (!Coll_SphereVsSphere(ray, &s3->unk_70)) {
        return 0;
    }
    if (s3->model == NULL || (h = *s3->model) == NULL) {
        return 0;
    }
    if (h->res == NULL || (c = *h->res) == NULL) {
        return 0;
    }
    tbl = (CollMeshOffsets *)((u32)c + 0x40 + c->mesh_count * 16 + c->motion_count * 8 +
                              c->unk_18 * 4);
    a2 = *c->base_w;
    v = Mdl_GetFrameData(s3->model);
    if (v == NULL || c->unk_1C == 0) {
        return 0;
    }
    memset(&buf, 0, 0x40);
    best = 1.0f;
    if (!(ray->d.w <= 0.0f)) {
        best += ray->p.w / ray->d.w;
    }
    for (i = g->draw_mode.blend.skip_mesh_0 != 0; i < h->bone_count; i++) {
        k = *(u8 *)(v + i * 0x140 + 0x332);
        if (k != 0xFF && k < c->unk_1C) {
            ent = tbl[k];
            if (ent[MESH_COUNTS] != 0 && ent[MESH_BOUNDS] != 0 &&
                    Coll_RayVsMesh(&buf, ent, a2, ray, (Mtx *)(v + (i + 1) * 0x140 + 0xC0), f1,
                            !(s3->unk_60 > 1.0f)) != 0 &&
                    buf.contact[0].w < best) {
                best = buf.contact[0].w;
                sceVu0CopyVector(&out->contact[0], &buf.contact[0]);
                sceVu0CopyVector(&out->contact[1], &buf.contact[1]);
                out->model = c;
                out->group_counts = buf.group_counts;
                out->strip = buf.strip;
                out->vertex = buf.vertex;
                out->part = i;
                out->object = o;
                out->state = s3;
                out->entry = e;
                found = 1;
                if (f2) {
                    return found;
                }
            }
        }
    }
    return found;
}

s32 MapColl_CapsuleCast(MapObjArea *o, CollHit *out, Vec *ray, u16 idx, u8 f1, u8 f2) {
    MapObjNode *g;
    MapObjState *s2;
    MdlRes *c;
    s32 found;
    s32 i;
    s8 *v;
    s32 off;
    MapObjEntry *e;
    MdlInst **p;
    MdlInst *h;
    CollMeshOffsets *tbl;
    u8 *data;
    s32 *ent;
    u32 k;

    found = 0;
    if (D_00222A52[0].f.b4) {
        return 0;
    }
    if (!f1 || o == NULL) {
        return 0;
    }
    if (o->flags.f.b1 || !o->flags.f.b0) {
        return 0;
    }
    if (!(idx < o->entry_count)) {
        return 0;
    }
    e = &o->entries[idx];
    s2 = &o->states[idx];
    g = &o->nodes[e->node_index];
    if (!g->flags.f.b6) {
        return 0;
    }
    if ((s2->status) || s2->b20 || !s2->b19) {
        return 0;
    }
    if (!Coll_SegmentVsSphere(ray, ray + 1, &s2->unk_70, 0.0f)) {
        return 0;
    }
    if ((p = s2->model) == NULL || (h = *p) == NULL) {
        return 0;
    }
    if (h->res == NULL || (c = *h->res) == NULL) {
        return 0;
    }
    tbl = (CollMeshOffsets *)((u32)c + 0x40 + c->mesh_count * 16 + c->motion_count * 8 +
                              c->unk_18 * 4);
    data = *c->base;
    v = Mdl_GetFrameData(p);
    if (v == NULL || c->unk_1C == 0) {
        return 0;
    }
    for (i = g->draw_mode.blend.skip_mesh_0 != 0; i < h->bone_count; i++) {
        k = *(u8 *)(v + i * 0x140 + 0x332);
        if (k != 0xFF && k < c->unk_1C) {
            ent = tbl[k];
            if (ent[MESH_COUNTS] != 0 && ent[MESH_BOUNDS] != 0 &&
                    Coll_CapsuleVsMesh(out, ent, data, ray, ray + 1,
                            (Mtx *)(v + (i + 1) * 0x140 + 0xC0), f1, !(s2->unk_60 > 1.0f)) != 0) {
                out->model = c;
                out->part = i;
                out->object = o;
                out->state = s2;
                out->entry = e;
                found = 1;
                if (f2) {
                    return found;
                }
            }
        }
    }
    return found;
}

s32 MapColl_SphereCast(MapObjArea *o, CollHit *out, Vec *p, u16 idx, u8 f1, u8 f2) {
    s8 *v;
    MapObjState *e;
    MdlRes *c;
    MapObjNode *t;
    s32 i;
    s32 found;
    MapObjEntry *s;
    MdlInst *h;
    CollMeshOffsets *tbl;
    s32 *ent;
    u8 *data;
    u32 k;
    f32 r;

    found = 0;
    if (D_00222A52[0].f.b4) {
        return 0;
    }
    if (!f1 || o == NULL) {
        return 0;
    }
    if (o->flags.f.b1 || !o->flags.f.b0) {
        return 0;
    }
    if (!(idx < o->entry_count)) {
        return 0;
    }
    s = &o->entries[idx];
    e = &o->states[idx];
    t = &o->nodes[s->node_index];
    if (!t->flags.f.b6) {
        return 0;
    }
    if ((e->status) || e->b20 || !e->b19) {
        return 0;
    }
    r = e->unk_70.w + p->w;
    if (!(Vec_DistSq(p, &e->unk_70) <= r * r)) {
        return 0;
    }
    if (e->model == NULL || (h = *e->model) == NULL) {
        return 0;
    }
    if (h->res == NULL || (c = (MdlRes *)*h->res) == NULL) {
        return 0;
    }
    tbl = (CollMeshOffsets *)((u32)c + 0x40 + c->mesh_count * 16 + c->motion_count * 8 +
                              c->unk_18 * 4);
    data = (u8 *)*c->base_w;
    v = Mdl_GetFrameData(e->model);
    if (v == NULL || c->unk_1C == 0) {
        return 0;
    }
    for (i = t->draw_mode.blend.skip_mesh_0 != 0; i < h->bone_count; i++) {
        k = *(u8 *)(v + i * 0x140 + 0x332);
        if (k != 0xFF && k < c->unk_1C) {
            ent = tbl[k];
            if (ent[MESH_COUNTS] != 0 && ent[MESH_BOUNDS] != 0 &&
                    Coll_SphereVsMesh(out, ent, data, p, (Mtx *)(v + (i + 1) * 0x140 + 0xC0), f1,
                            !(e->unk_60 > 1.0f)) != 0) {
                out->model = c;
                out->part = i;
                out->object = o;
                out->state = e;
                out->entry = s;
                found = 1;
                if (f2) {
                    return found;
                }
            }
        }
    }
    return found;
}

s32 MapColl_RayCastAll(MapObjArea *o, CollHit *out, CollSegment *ray, u8 f1, u8 f2) {
    CollHit buf;
    MapPartState *s3;
    MdlRes *c;
    s32 i;
    s32 found;
    s8 *v;
    MapPart *e;
    CollMeshOffsets *tbl;
    s32 a2;
    s32 *ent;
    u32 k;
    f32 best;

    found = 0;
    if (!f1 || o == NULL) {
        return 0;
    }
    if (o->flags.f.b1 || !o->flags.f.b0) {
        return 0;
    }
    if (o->res == NULL || (c = *o->res) == NULL) {
        return 0;
    }
    e = o->parts;
    s3 = o->part_states;
    tbl = (CollMeshOffsets *)((u32)c + 0x40 + c->mesh_count * 16 + c->motion_count * 8 +
                              c->unk_18 * 4);
    a2 = *c->base_w;
    v = Mdl_GetFrameData(s3->model);
    if (v == NULL || c->unk_1C == 0) {
        return 0;
    }
    memset(&buf, 0, 0x40);
    best = 1.0f;
    if (!(ray->d.w <= 0.0f)) {
        best += ray->p.w / ray->d.w;
    }
    for (i = 0; i < o->part_count; i++, e++, s3++) {
        if (e->coll_mesh != -1 && s3->flags.f.b0 && !s3->flags.f.b1) {
            k = *(u8 *)(v + i * 0x140 + 0x332);
            if (k != 0xFF && k < c->unk_1C) {
                ent = tbl[k];
                if (ent[MESH_COUNTS] != 0 && ent[MESH_BOUNDS] != 0 &&
                        Coll_RayVsMesh(&buf, ent, a2, ray, (Mtx *)(v + (i + 1) * 0x140 + 0xC0), f1,
                                1) != 0 &&
                        buf.contact[0].w < best) {
                    best = buf.contact[0].w;
                    sceVu0CopyVector(&out->contact[0], &buf.contact[0]);
                    sceVu0CopyVector(&out->contact[1], &buf.contact[1]);
                    out->model = c;
                    out->group_counts = buf.group_counts;
                    out->strip = buf.strip;
                    out->vertex = buf.vertex;
                    out->part = i;
                    out->object = o;
                    out->state = NULL;
                    out->entry = NULL;
                    found = 1;
                    if (f2) {
                        return found;
                    }
                }
            }
        }
    }
    return found;
}
