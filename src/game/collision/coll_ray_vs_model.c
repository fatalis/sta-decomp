#include "game/math.h"
#include "game/gfx.h"
#include "game/collision_mesh.h"

s32 Coll_RayVsModel(
        CollHit *out, MdlInst *inst, CollLine *ray, u8 mask, MapObjArea *area, s32 first) {
    u8 *header;
    MdlFrame *frame;
    MdlRes *model;
    MdlHitGroup *groups;
    u8 *file;
    u32 layer;
    s32 hit;
    u16 *strip_counts;
    u8 *verts;
    s32 part;
    u32 mesh;
    CollBounds *strip_box;
    CollStripVertices *strip_data;
    s32 i;
    s32 tri_index;
    CollMeshStrip *strip;
    s32 two_sided;
    CollMeshVertex *vertex;
    CollBounds *group_box;
    Vec *corner;
    CollHit tri_hit;
    f32 dist;
    Vec start;
    Vec end;
    Mtx mtx;
    Mtx rot;
    Vec tri[3];
    Vec normal;

    hit = 0;
    if (inst == 0) {
        return 0;
    }
    if (inst->res == 0) {
        return 0;
    }
    if ((model = *inst->res) == 0) {
        return 0;
    }
    /* Retail adds each count in its own register: the steps below keep that. */
    header = (u8 *)model->meshes;
    header = (u8 *)((s32)header + model->mesh_count * 16);
    groups = (MdlHitGroup *)(header + model->motion_count * 8);
    groups = (MdlHitGroup *)((u8 *)groups + model->track_count * 4);
    file = model->file->addr;
    frame = (MdlFrame *)((s32)inst->data +
                         gs_dbuff_index * (inst->bone_count * sizeof(MdlBone) + sizeof(MdlFrame)));
    if (model->hitg_count == 0) {
        return 0;
    }
    sceVu0CopyVector(&start, ray->start);
    start.w = 1.0f;
    sceVu0CopyVector(&end, ray->end);
    end.w = 1.0f;
    for (layer = 0; layer < 8; layer++) {
        if (!((1 << layer) & mask)) {
            continue;
        }
        for (part = first != 0; part < inst->bone_count; part++) {
            MdlHitGroup *group;

            if (area) {
                MapPartState *part_state = &area->part_states[part];

                if (!part_state->flags.f.b0 || part_state->flags.f.b1) {
                    continue;
                }
            }
            mesh = frame->bones[part + 1].coll_mesh;
            if (mesh == 0xFF) {
                continue;
            }
            if (mesh >= model->hitg_count) {
                continue;
            }
            sceVu0CopyMatrix(&mtx, &frame->bones[part + 1].m);
            sceVu0CopyMatrix(&rot, &frame->bones[part + 1].m);
            sceVu0CopyVector(&rot.m[3], &vec_zero);
            group = &groups[mesh];
            if (!group->hitg_offset) {
                continue;
            }
            if (!group->hbbx_offset) {
                continue;
            }
            if (!group->hitg_offsets[layer]) {
                continue;
            }
            if (!group->hbbx_offsets[layer]) {
                continue;
            }
            strip_counts = (u16 *)(file + group->hitg_offset);
            strip_box = (CollBounds *)(file + group->hbbx_offsets[layer]);
            verts = (u8 *)(file + group->unk_4);
            strip = (CollMeshStrip *)(file + group->hitg_offsets[layer]);
            group_box = (CollBounds *)(file + group->hbbx_offset);
            if (area && !Coll_BoxOverlap(&start, &end, &(group_box + 1)[layer], &mtx)) {
                continue;
            }
            for (i = 0; i < strip_counts[layer]; i++, strip++, strip_box++) {
                two_sided = 0;
                if (area && !Coll_BoxOverlap(&start, &end, strip_box, &mtx)) {
                    continue;
                }
                if (game_settings.only_strip != -1 && i != game_settings.only_strip) {
                    continue;
                }
                strip_data = (CollStripVertices *)(verts + strip->vertex_offset);
                vertex = strip_data->vertices;
                if (strip_data->corners[0].two_sided) {
                    two_sided = 1;
                }
                sceVu0CopyVector(&tri[0], &strip_data->corners[0].x);
                tri[0].w = 1.0f;
                sceVu0CopyVector(&tri[1], &strip_data->corners[1].x);
                tri[1].w = 1.0f;
                sceVu0ApplyMatrix(&tri[0], &mtx, &tri[0]);
                sceVu0ApplyMatrix(&tri[1], &mtx, &tri[1]);
                for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++, vertex++) {
                    corner = &tri[(tri_index + 2) % 3];
                    sceVu0CopyVector(corner, &vertex->x);
                    corner->w = 1.0f;
                    sceVu0ApplyMatrix(corner, &mtx, corner);
                    sceVu0ApplyMatrix(&normal, &rot, &vertex->normal);
                    sceVu0Normalize(&normal, &normal);
                    normal.w = 0.0f;
                    if (game_settings.only_triangle != -1 &&
                            tri_index != game_settings.only_triangle) {
                        continue;
                    }
                    if (Coll_SweptVsTriangle(&tri_hit, &start, &end, tri, &normal, tri_index,
                                two_sided, &dist)) {
                        sceVu0CopyVector(&end, tri_hit.contact[0]);
                        end.w = 1.0f;
                        sceVu0CopyVector(out->contact[0], tri_hit.contact[0]);
                        sceVu0CopyVector(out->contact[1], tri_hit.contact[1]);
                        out->model = model;
                        hit = 1;
                        out->group_counts = strip_counts;
                        out->strip = strip;
                        out->vertex = vertex;
                        out->part = part;
                    }
                }
            }
        }
    }
    return hit;
}
