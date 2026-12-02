#include "game/collision.h"
#include "game/math.h"
#include "game/collision_mesh.h"
#include "sdk/libvu0.h"

s32 Coll_RayVsMesh(
        CollHit *out, s32 *mesh, s32 base, CollSegment *ray, Mtx *m, u8 mask, u8 check_bounds) {
    u16 *count;
    CollBounds *strip_box;
    CollMeshStrip *strip;
    s32 strip_index;
    CollMeshVertex *vertex;
    s32 tri_index;
    u8 *strip_head;
    u16 *counts;
    CollBounds *group_box;
    u32 group;
    u8 *verts;
    s32 hit;
    s32 two_sided;
    f32 best;
    Mtx inv;
    Vec local_end;
    Vec local_start;
    Vec seg_pts[2];
    CollHit tri_hit;
    Vec tri[3];
    Vec *corner;

    hit = 0;
    if (mesh[MESH_COUNTS] == 0) {
        return 0;
    }
    if (mesh[MESH_BOUNDS] == 0) {
        return 0;
    }
    counts = (u16 *)(base + mesh[MESH_COUNTS]);
    group_box = (CollBounds *)(base + mesh[MESH_BOUNDS]);
    verts = (u8 *)(base + mesh[MESH_VERTICES]);
    sceVu0CopyVector(&seg_pts[0], ray->p);
    seg_pts[0].w = 1.0f;
    sceVu0ScaleVector(&seg_pts[1], ray->d, ray->d[3]);
    sceVu0AddVector(&seg_pts[1], &seg_pts[1], &seg_pts[0]);
    seg_pts[1].w = 1.0f;
    sceVu0InversMatrix(&inv, m);
    sceVu0ApplyMatrix(&local_start, &inv, &seg_pts[0]);
    sceVu0ApplyMatrix(&local_end, &inv, &seg_pts[1]);
    best = 1.0f;
    if (!(ray->d[3] <= 0.0f)) {
        best += ray->p[3] / ray->d[3];
    }
    count = counts;
    for (group = 0; group < 8; mesh++, group_box++, group++) {
        if (!((1 << group) & mask)) {
            continue;
        }
        if (!mesh[MESH_STRIP_OFFSETS]) {
            continue;
        }
        if (!mesh[MESH_STRIP_BOUNDS]) {
            continue;
        }
        if (check_bounds && !Coll_RayVsAabb(&local_start, &local_end, ray->p[3], &group_box[1])) {
            continue;
        }
        strip = (CollMeshStrip *)(base + mesh[MESH_STRIP_OFFSETS]);
        strip_box = (CollBounds *)(base + mesh[MESH_STRIP_BOUNDS]);
        for (strip_index = 0; strip_index < count[group]; strip_index++, strip++, strip_box++) {
            two_sided = 0;
            if (game_settings.only_strip != -1 && strip_index != game_settings.only_strip) {
                continue;
            }
            if (check_bounds && !Coll_RayVsAabb(&local_start, &local_end, ray->p[3], strip_box)) {
                continue;
            }
            strip_head = verts + strip->vertex_offset;
            vertex = (CollMeshVertex *)(strip_head + 0x20);
            if (strip_head[0xC] & 1) {
                two_sided = 1;
            }
            sceVu0CopyVector(&tri[0], strip_head);
            tri[0].w = 1.0f;
            sceVu0CopyVector(&tri[1], strip_head + 0x10);
            tri[1].w = 1.0f;
            sceVu0ApplyMatrix(&tri[0], m, &tri[0]);
            sceVu0ApplyMatrix(&tri[1], m, &tri[1]);
            for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++, vertex++) {
                corner = &tri[(tri_index + 2) % 3];
                sceVu0CopyVector(corner, vertex);
                corner->w = 1.0f;
                sceVu0ApplyMatrix(corner, m, corner);
                if (game_settings.only_triangle != -1 && tri_index != game_settings.only_triangle) {
                    continue;
                }
                if (Coll_TestTriangle(&tri_hit, ray, tri, vertex, m, tri_index, two_sided) &&
                        tri_hit.contact[0][3] < best) {
                    best = tri_hit.contact[0][3];
                    sceVu0CopyVector(out->contact[0], tri_hit.contact[0]);
                    sceVu0CopyVector(out->contact[1], tri_hit.contact[1]);
                    out->group_counts = counts;
                    hit = 1;
                    out->strip = strip;
                    out->vertex = vertex;
                    out->state = 0;
                    out->entry = 0;
                }
            }
        }
    }
    return hit;
}

s32 Coll_CapsuleVsMesh(CollHit *out, CollMeshOffsets offsets, u8 *base, CollisionVector start,
        CollisionVector end, Mtx *m, u8 mask, u8 check_bounds) {
    Mtx inv;
    Mtx rot;
    Vec local[2];
    Vec seg_pts[2];
    CollHit hit;
    Vec tri[3];
    Vec normal;
    s32 dist;
    u16 *count;
    s8 *strip;
    CollBounds *strip_box;
    s32 strip_index;
    s8 *vertex;
    s32 tri_index;
    Vec *corner;
    u16 *counts;
    CollBounds *group_box;
    u32 group;
    u8 *verts;
    s32 hit_any;
    s32 two_sided;
    s32 bits;

    hit_any = 0;
    if (offsets[MESH_COUNTS] == 0) {
        return 0;
    }
    if (offsets[MESH_BOUNDS] == 0) {
        return 0;
    }
    counts = (u16 *)(base + offsets[MESH_COUNTS]);
    group_box = (CollBounds *)(base + offsets[MESH_BOUNDS]);
    verts = base + offsets[MESH_VERTICES];
    sceVu0CopyVector(&seg_pts[0], start);
    seg_pts[0].w = 1.0f;
    sceVu0CopyVector(&seg_pts[1], end);
    seg_pts[1].w = 1.0f;
    sceVu0InversMatrix(&inv, m);
    sceVu0ApplyMatrix(&local[0], &inv, &seg_pts[0]);
    sceVu0ApplyMatrix(&local[1], &inv, &seg_pts[1]);
    sceVu0CopyMatrix(&rot, m);
    sceVu0CopyVector(&rot.m[3], &vec_zero);
    count = counts;
    bits = mask;
    for (group = 0; group < 8; group++) {
        if (((1 << group) & bits) && offsets[MESH_STRIP_OFFSETS] != 0 &&
                offsets[MESH_STRIP_BOUNDS] != 0) {
            if (!check_bounds || Coll_RayVsAabb(&local[0], &local[1], 0.0f, &group_box[1])) {
                strip = (s8 *)(base + offsets[MESH_STRIP_OFFSETS]);
                strip_box = (CollBounds *)(base + offsets[MESH_STRIP_BOUNDS]);
                for (strip_index = 0; strip_index < *count; strip_index++) {
                    two_sided = 0;
                    if (game_settings.only_strip == -1 || strip_index == game_settings.only_strip) {
                        if (!check_bounds ||
                                Coll_RayVsAabb(&local[0], &local[1], 0.0f, strip_box)) {
                            corner = (Vec *)(verts + *(s32 *)(strip + 4));
                            vertex = (s8 *)corner + 0x20;
                            if (*((u8 *)corner + 0xC) & 1) {
                                two_sided = 1;
                            }
                            sceVu0CopyVector(&tri[0], corner);
                            tri[0].w = 1.0f;
                            sceVu0CopyVector(&tri[1], (s8 *)corner + 0x10);
                            tri[1].w = 1.0f;
                            sceVu0ApplyMatrix(&tri[0], m, &tri[0]);
                            sceVu0ApplyMatrix(&tri[1], m, &tri[1]);
                            for (tri_index = 0; tri_index < *(u16 *)strip - 2; tri_index++) {
                                corner = &tri[(tri_index + 2) % 3];
                                sceVu0CopyVector(corner, vertex);
                                corner->w = 1.0f;
                                sceVu0ApplyMatrix(corner, m, corner);
                                if (game_settings.only_triangle == -1 ||
                                        tri_index == game_settings.only_triangle) {
                                    sceVu0ApplyMatrix(&normal, &rot, vertex + 0x10);
                                    sceVu0Normalize(&normal, &normal);
                                    normal.w = 0.0f;
                                    if (Coll_SweptVsTriangle(&hit, (Vec *)(&seg_pts[0]),
                                                (Vec *)(&seg_pts[1]), (Vec *)(tri),
                                                (Vec *)(&normal), tri_index, two_sided,
                                                (f32 *)(&dist))) {
                                        sceVu0CopyVector(&seg_pts[1], hit.contact[0]);
                                        seg_pts[1].w = 1.0f;
                                        sceVu0CopyVector(out->contact[0], hit.contact[0]);
                                        sceVu0CopyVector(out->contact[1], hit.contact[1]);
                                        out->group_counts = counts;
                                        hit_any = 1;
                                        out->strip = (CollMeshStrip *)strip;
                                        out->vertex = (CollMeshVertex *)vertex;
                                        out->state = NULL;
                                        out->entry = NULL;
                                    }
                                }
                                vertex += 0x30;
                            }
                        }
                    }
                    strip += 0x20;
                    strip_box++;
                }
            }
        }
        offsets++;
        group_box++;
        count++;
    }
    sceVu0CopyVector(start, &seg_pts[0]);
    sceVu0CopyVector(end, &seg_pts[1]);
    return hit_any;
}
