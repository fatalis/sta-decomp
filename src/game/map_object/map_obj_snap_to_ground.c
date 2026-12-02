#include "game/map.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/model.h"
#include "game/map_object.h"

void MapObj_TriggerBySwing(sceVu0FVECTOR pos, sceVu0FVECTOR rot, f32 reach, f32 max_height) {
    MapObjNode *node;
    MapObjArea ***handle;
    s32 slot;
    MapObjArea *area;
    s32 index;
    MapObjState *state;
    MapObjEntry *entry;
    MdlFrame *frame;
    MdlInst *model;
    MdlInst **model_handle;
    MapObjState *sel_state;
    MapObjNode *sel_node;
    f32 scale_x;
    f32 scale;
    f32 range;
    f32 turn;
    f32 wrapped;
    f32 angle_diff;
    Vec delta;

    for (slot = 0, handle = map_areas; slot < 2; slot++, handle++) {
        if (*handle == NULL) {
            continue;
        }
        area = **handle;
        if (area == NULL) {
            continue;
        }
        if (area->flags.f.b1) {
            continue;
        }
        if (!area->flags.f.b0) {
            continue;
        }
        for (index = 0; index < area->entry_count; index++) {
            entry = &area->entries[index];
            state = &area->states[index];
            node = &area->nodes[entry->node_index];
            frame = Mdl_GetFrameData(state->model);
            if (node->type != 4) {
                continue;
            }
            if (!state->visible) {
                continue;
            }
            if (state->status) {
                continue;
            }
            if (state->struck) {
                continue;
            }
            scale_x = (1.0f / 4096.0f) * u2f(entry->scale_x);
            scale = (1.0f / 4096.0f) * u2f(entry->scale_z);
            /* Keep the retail branch layout for the maximum of the X and Z scales. */
            if (scale_x < scale) {
                scale = scale;
            } else {
                scale = scale_x;
            }
            range = reach * scale;
            sceVu0SubVector(&delta, pos, &frame->bones[1].m.m[3]);
            if (!(fabsf(delta.y) <= max_height)) {
                continue;
            }
            delta.y = 0.0f;
            if (!(sceVu0InnerProduct(&delta, &delta) <= range * range)) {
                continue;
            }
            sceVu0ScaleVector(&delta, &delta, -1.0f);
            range = PI + rot[1];
            turn = range < 0.0f ? TWO_PI : 0.0f;
            wrapped = range - TWO_PI * (s32)(INV_TWO_PI * range);
            angle_diff = atan2f(-delta.x, -delta.z) - (wrapped + turn - PI);
            if (!(fabsf(WRAP(angle_diff)) <= 1.39626348f)) {
                continue;
            }
            state->status = 1;
            sel_state = &area->states[index];
            sel_node = &area->nodes[area->entries[index].node_index];
            if ((sel_state->status) && sel_node->flags.f.b3) {
                sel_node = &area->nodes[sel_node->alternate_node_index];
                model_handle = sel_state->alternate_model;
            } else {
                model_handle = sel_state->model;
            }
            model = *model_handle;
            if (sel_node->flags.f.b2) {
                MapObj_SetAnimFrame(area, index, 1, 0, 0.0f, 1.0f);
                Mdl_AnimateAll(model, model->motion, model->frame);
            } else if (sel_node->flags.f.b7) {
                state->status = 2;
                state->timer = 1.0f;
            } else {
                state->status = 3;
                state->finished = 1;
            }
            sceVu0CopyVector(&model->root_offset, &area->offset);
            Mdl_UpdateBoneMatricesCur(model, &state->transform);
            state->struck = 1;
        }
    }
}
