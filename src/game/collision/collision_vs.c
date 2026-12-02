#include "game/math.h"
#include "game/collision_mesh.h"

s32 Coll_RayVsMesh(CollHit *out, CollMeshOffsets mesh, u8 *base, CollSegment *ray, Mtx *m, u8 mask,
        u8 check_bounds) {
    u16 *count;
    CollBounds *strip_box;
    CollMeshStrip *strip;
    s32 strip_index;
    CollMeshVertex *vertex;
    s32 tri_index;
    CollStripVertices *strip_data;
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
    verts = base + mesh[MESH_VERTICES];
    sceVu0CopyVector(&seg_pts[0], &ray->p);
    seg_pts[0].w = 1.0f;
    sceVu0ScaleVector(&seg_pts[1], &ray->d, ray->d.w);
    sceVu0AddVector(&seg_pts[1], &seg_pts[1], &seg_pts[0]);
    seg_pts[1].w = 1.0f;
    sceVu0InversMatrix(&inv, m);
    sceVu0ApplyMatrix(&local_start, &inv, &seg_pts[0]);
    sceVu0ApplyMatrix(&local_end, &inv, &seg_pts[1]);
    best = 1.0f;
    if (!(ray->d.w <= 0.0f)) {
        best += ray->p.w / ray->d.w;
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

        if (check_bounds && !Coll_RayVsAabb(&local_start, &local_end, ray->p.w, &group_box[1])) {
            continue;
        }

        strip = (CollMeshStrip *)(base + mesh[MESH_STRIP_OFFSETS]);
        strip_box = (CollBounds *)(base + mesh[MESH_STRIP_BOUNDS]);
        for (strip_index = 0; strip_index < count[group]; strip_index++, strip++, strip_box++) {
            two_sided = 0;
            if (game_settings.only_strip != -1 && strip_index != game_settings.only_strip) {
                continue;
            }

            if (check_bounds && !Coll_RayVsAabb(&local_start, &local_end, ray->p.w, strip_box)) {
                continue;
            }

            strip_data = (CollStripVertices *)(verts + strip->vertex_offset);
            vertex = strip_data->vertices;
            if (strip_data->corners[0].two_sided) {
                two_sided = 1;
            }

            sceVu0CopyVector(&tri[0], (Vec *)&strip_data->corners[0].x);
            tri[0].w = 1.0f;
            sceVu0CopyVector(&tri[1], (Vec *)&strip_data->corners[1].x);
            tri[1].w = 1.0f;
            sceVu0ApplyMatrix(&tri[0], m, &tri[0]);
            sceVu0ApplyMatrix(&tri[1], m, &tri[1]);
            for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++, vertex++) {
                corner = &tri[(tri_index + 2) % 3];
                sceVu0CopyVector(corner, (Vec *)&vertex->x);
                corner->w = 1.0f;
                sceVu0ApplyMatrix(corner, m, corner);
                if (game_settings.only_triangle != -1 && tri_index != game_settings.only_triangle) {
                    continue;
                }

                if (Coll_TestTriangle(&tri_hit, ray, tri, vertex, m, tri_index, two_sided) &&
                        tri_hit.contact[0].w < best) {
                    best = tri_hit.contact[0].w;
                    sceVu0CopyVector(&out->contact[0], &tri_hit.contact[0]);
                    sceVu0CopyVector(&out->contact[1], &tri_hit.contact[1]);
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
    f32 dist;
    u16 *count;
    CollMeshStrip *strip;
    CollBounds *strip_box;
    s32 strip_index;
    CollMeshVertex *vertex;
    s32 tri_index;
    Vec *corner;
    CollStripVertices *strip_data;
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
                strip = (CollMeshStrip *)(base + offsets[MESH_STRIP_OFFSETS]);
                strip_box = (CollBounds *)(base + offsets[MESH_STRIP_BOUNDS]);
                for (strip_index = 0; strip_index < *count; strip_index++) {
                    two_sided = 0;
                    if (game_settings.only_strip == -1 || strip_index == game_settings.only_strip) {
                        if (!check_bounds ||
                                Coll_RayVsAabb(&local[0], &local[1], 0.0f, strip_box)) {
                            strip_data = (CollStripVertices *)(verts + strip->vertex_offset);
                            vertex = strip_data->vertices;
                            if (strip_data->corners[0].two_sided) {
                                two_sided = 1;
                            }

                            sceVu0CopyVector(&tri[0], (Vec *)&strip_data->corners[0].x);
                            tri[0].w = 1.0f;
                            sceVu0CopyVector(&tri[1], (Vec *)&strip_data->corners[1].x);
                            tri[1].w = 1.0f;
                            sceVu0ApplyMatrix(&tri[0], m, &tri[0]);
                            sceVu0ApplyMatrix(&tri[1], m, &tri[1]);
                            for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++) {
                                corner = &tri[(tri_index + 2) % 3];
                                sceVu0CopyVector(corner, (Vec *)&vertex->x);
                                corner->w = 1.0f;
                                sceVu0ApplyMatrix(corner, m, corner);
                                if (game_settings.only_triangle == -1 ||
                                        tri_index == game_settings.only_triangle) {
                                    sceVu0ApplyMatrix(&normal, &rot, &vertex->normal);
                                    sceVu0Normalize(&normal, &normal);
                                    normal.w = 0.0f;
                                    if (Coll_SweptVsTriangle(&hit, &seg_pts[0], &seg_pts[1], tri,
                                                &normal, tri_index, two_sided, &dist)) {
                                        sceVu0CopyVector(&seg_pts[1], &hit.contact[0]);
                                        seg_pts[1].w = 1.0f;
                                        sceVu0CopyVector(&out->contact[0], &hit.contact[0]);
                                        sceVu0CopyVector(&out->contact[1], &hit.contact[1]);
                                        out->group_counts = counts;
                                        hit_any = 1;
                                        out->strip = strip;
                                        out->vertex = vertex;
                                        out->state = NULL;
                                        out->entry = NULL;
                                    }
                                }

                                vertex++;
                            }
                        }
                    }

                    strip++;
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

static inline s32 Coll_SphereInBounds(Vec *p, CollBounds *b, f32 radius) {
    if (p->x + radius < b->min.x || !(p->x - radius <= b->max.x)) {
        return 0;
    }

    if (p->y + radius < b->min.y || !(p->y - radius <= b->max.y)) {
        return 0;
    }

    if (p->z + radius < b->min.z || !(p->z - radius <= b->max.z)) {
        return 0;
    }

    return 1;
}

s32 Coll_SphereVsMesh(CollHit *out, CollMeshOffsets offsets, u8 *data, CollisionVector sphere,
        Mtx *transform, u8 mask, u8 check_bounds) {
    u16 *count;
    CollBounds *strip_bounds;
    CollMeshStrip *strip;
    s32 strip_index;
    CollMeshVertex *vertex;
    s32 tri_index;
    CollStripVertices *strip_data;
    u16 *counts;
    CollBounds *group_bounds;
    u32 group;
    u8 *vertex_data;
    s32 hit;
    s32 flags;
    f32 radius;
    f32 distance;
    Mtx inverse;
    Mtx rotation;
    Vec local_center;
    Vec world_sphere;
    CollHit tri_hit;
    Vec tri[3];
    Vec normal;
    Vec push;
    Vec *corner;

    hit = 0;
    if (offsets[MESH_COUNTS] == 0) {
        return 0;
    }

    if (offsets[MESH_BOUNDS] == 0) {
        return 0;
    }

    counts = (u16 *)(data + offsets[MESH_COUNTS]);
    group_bounds = (CollBounds *)(data + offsets[MESH_BOUNDS]);
    vertex_data = data + offsets[MESH_VERTICES];
    radius = sphere->w;
    sceVu0CopyVector(&world_sphere, sphere);
    sceVu0CopyVector(&local_center, sphere);
    local_center.w = 1.0f;
    sceVu0InversMatrix(&inverse, transform);
    sceVu0ApplyMatrix(&local_center, &inverse, &local_center);
    sceVu0CopyMatrix(&rotation, transform);
    sceVu0CopyVector(&rotation.m[3], &vec_zero);
    count = counts;
    for (group = 0; group < 8; offsets++, group_bounds++, group++, count++) {
        if (!((1 << group) & mask)) {
            continue;
        }

        if (!offsets[MESH_STRIP_OFFSETS]) {
            continue;
        }

        if (!offsets[MESH_STRIP_BOUNDS]) {
            continue;
        }

        if (check_bounds && !Coll_SphereInBounds(&local_center, &group_bounds[1], radius)) {
            continue;
        }

        strip = (CollMeshStrip *)(data + offsets[MESH_STRIP_OFFSETS]);
        strip_bounds = (CollBounds *)(data + offsets[MESH_STRIP_BOUNDS]);
        for (strip_index = 0; strip_index < *count; strip_index++, strip++, strip_bounds++) {
            flags = 0;
            if (game_settings.only_strip != -1 && strip_index != game_settings.only_strip) {
                continue;
            }

            if (check_bounds && !Coll_SphereInBounds(&local_center, strip_bounds, radius)) {
                continue;
            }

            strip_data = (CollStripVertices *)(vertex_data + strip->vertex_offset);
            vertex = strip_data->vertices;
            if (strip_data->corners[0].two_sided) {
                flags = 1;
            }

            sceVu0CopyVector(&tri[0], (Vec *)&strip_data->corners[0].x);
            tri[0].w = 1.0f;
            sceVu0CopyVector(&tri[1], (Vec *)&strip_data->corners[1].x);
            tri[1].w = 1.0f;
            sceVu0ApplyMatrix(&tri[0], transform, &tri[0]);
            sceVu0ApplyMatrix(&tri[1], transform, &tri[1]);
            for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++, vertex++) {
                corner = &tri[(tri_index + 2) % 3];
                sceVu0CopyVector(corner, (Vec *)&vertex->x);
                corner->w = 1.0f;
                sceVu0ApplyMatrix(corner, transform, corner);
                if (game_settings.only_triangle != -1 && tri_index != game_settings.only_triangle) {
                    continue;
                }

                sceVu0ApplyMatrix(&normal, &rotation, &vertex->normal);
                sceVu0Normalize(&normal, &normal);
                normal.w = 0.0f;
                if (Coll_SphereVsTriangle((Vec *)tri_hit.contact, &world_sphere, tri, &normal,
                            tri_index, flags, &distance)) {
                    sceVu0ScaleVector(&push, &tri_hit.contact[1], radius);
                    sceVu0AddVector(&world_sphere, &push, &tri_hit.contact[0]);
                    world_sphere.w = radius;
                    sceVu0CopyVector(&out->contact[0], &tri_hit.contact[0]);
                    sceVu0CopyVector(&out->contact[1], &tri_hit.contact[1]);
                    out->group_counts = counts;
                    hit = 1;
                    out->strip = strip;
                    out->vertex = vertex;
                    out->state = NULL;
                    out->entry = NULL;
                }
            }
        }
    }

    sceVu0CopyVector(sphere, &world_sphere);
    sphere->w = radius;

    return hit;
}
