#include "common.h"
#include "game/math.h"
#include "sdk/libvu0.h"
#include "game/mdl.h"
#include "game/data.h"
#include "game/collision.h"
#include "game/collision_mesh.h"

s32 Coll_RayVsModel(CollHit *out, MdlInst *h, CollLine *ray, u8 mask, MapObjArea *area, s32 first) {
    u8 *headerStart;
    MdlFrame *frame;
    MdlRes *g;
    MdlHitGroup *hd;
    u8 *b160;
    u32 k;
    s32 ret;
    u16 *cnt;
    u8 *q4;
    s32 j;
    u32 c;
    CollBounds *bx;
    u8 *e;
    s32 i;
    s32 n;
    CollMeshStrip *it;
    s32 c0;
    CollMeshVertex *t;
    CollBounds *q8;
    Vec *v;
    CollHit res;
    f32 dist;
    Vec S0;
    Vec S1;
    Mtx M2;
    Mtx M1;
    Vec tri[3];
    Vec N;

    ret = 0;
    if (h == 0) {
        return 0;
    }
    if (h->res == 0) {
        return 0;
    }
    if ((g = *h->res) == 0) {
        return 0;
    }
    headerStart = g->meshes;
    headerStart = (u8 *)((s32)headerStart + g->mesh_count * 16);
    hd = (MdlHitGroup *)(headerStart + g->motion_count * 8);
    hd = (MdlHitGroup *)((u8 *)hd + g->track_count * 4);
    b160 = g->file->addr;
    frame = (MdlFrame *)((s32)h->data + sfx_all_sbss_00201F2C * (h->bone_count * 320 + 0x200));
    if (g->hitg_count == 0) {
        return 0;
    }
    sceVu0CopyVector(&S0, ray->start);
    S0.w = 1.0f;
    sceVu0CopyVector(&S1, ray->end);
    S1.w = 1.0f;
    for (k = 0; k < 8; k++) {
        if (!((1 << k) & mask)) {
            continue;
        }
        for (j = first != 0; j < h->bone_count; j++) {
            MdlHitGroup *hh;

            if (area) {
                MapPartState *ps = &area->part_states[j];

                if (!ps->flags.f.b0 || ps->flags.f.b1) {
                    continue;
                }
            }
            c = frame->bones[j + 1].coll_mesh;
            if (c == 0xFF) {
                continue;
            }
            if (c >= g->hitg_count) {
                continue;
            }
            sceVu0CopyMatrix(&M2, &frame->bones[j + 1].m);
            sceVu0CopyMatrix(&M1, &frame->bones[j + 1].m);
            sceVu0CopyVector(&M1.m[3], &zero_vec_003139A0);
            hh = &hd[c];
            if (!hh->hitg_offset) {
                continue;
            }
            if (!hh->hbbx_offset) {
                continue;
            }
            if (!hh->hitg_offsets[k]) {
                continue;
            }
            if (!hh->hbbx_offsets[k]) {
                continue;
            }
            cnt = (u16 *)(b160 + hh->hitg_offset);
            bx = (CollBounds *)(b160 + hh->hbbx_offsets[k]);
            q4 = (u8 *)(b160 + hh->unk_4);
            it = (CollMeshStrip *)(b160 + hh->hitg_offsets[k]);
            q8 = (CollBounds *)(b160 + hh->hbbx_offset);
            if (area && !Coll_BoxOverlap(&S0, &S1, &(q8 + 1)[k], &M2)) {
                continue;
            }
            for (i = 0; i < cnt[k]; i++, it++, bx++) {
                c0 = 0;
                if (area && !Coll_BoxOverlap(&S0, &S1, bx, &M2)) {
                    continue;
                }
                if (game_settings.only_strip != -1 && i != game_settings.only_strip) {
                    continue;
                }
                e = q4 + it->vertex_offset;
                t = (CollMeshVertex *)(e + 0x20);
                if (e[0xC] & 1) {
                    c0 = 1;
                }
                sceVu0CopyVector(&tri[0], e);
                tri[0].w = 1.0f;
                sceVu0CopyVector(&tri[1], e + 0x10);
                tri[1].w = 1.0f;
                sceVu0ApplyMatrix(&tri[0], &M2, &tri[0]);
                sceVu0ApplyMatrix(&tri[1], &M2, &tri[1]);
                for (n = 0; n < it->vertex_count - 2; n++, t++) {
                    v = &tri[(n + 2) % 3];
                    sceVu0CopyVector(v, t);
                    v->w = 1.0f;
                    sceVu0ApplyMatrix(v, &M2, v);
                    sceVu0ApplyMatrix(&N, &M1, &t->normal);
                    sceVu0Normalize(&N, &N);
                    N.w = 0.0f;
                    if (game_settings.only_triangle != -1 && n != game_settings.only_triangle) {
                        continue;
                    }
                    if (Coll_SweptVsTriangle(&res, &S0, &S1, tri, &N, n, c0, &dist)) {
                        sceVu0CopyVector(&S1, res.contact[0]);
                        S1.w = 1.0f;
                        sceVu0CopyVector(out->contact[0], res.contact[0]);
                        sceVu0CopyVector(out->contact[1], res.contact[1]);
                        out->model = g;
                        ret = 1;
                        out->group_counts = cnt;
                        out->strip = it;
                        out->vertex = t;
                        out->part = j;
                    }
                }
            }
        }
    }
    return ret;
}
