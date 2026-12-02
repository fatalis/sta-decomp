#include "game/map_object_records.h"
#include "game/map_object.h"

void MapObj_UpdateNearTrigger(MapObjArea *area, s32 index, f32 dt, f32 unused) {
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlFrame *frame;
    f32 scale_x, scale_z, scale;
    f32 radius;

    entry = &area->entries[index];
    state = &area->states[index];
    node = &area->nodes[entry->node_index];
    frame = Mdl_GetFrameData(state->model);
    if (state->struck) {
        MapObj_UpdateStatus(area, index, dt, unused);
        return;
    }
    scale_x = (1.0f / 4096.0f) * u2f(entry->scale_x);
    scale_z = (1.0f / 4096.0f) * u2f(entry->scale_z);
    scale = scale_x < scale_z ? scale_z : scale_x;
    radius = u2f(node->reach);
    /* The f32 cast preserves the retail multiply operand order in MWCC. */
    if (MapObj_IsActorNear(&frame->bones[1].m.m[3], node->unk_13.f.b3, radius * (f32)scale)) {
        if (!state->b22) {
            state->b22 = 1;
            MapObj_SetAnimFrame(area, index, 0xB, 0, 0.0f, 1.0f);
            return;
        }
    } else {
        state->b22 = 0;
    }
    if (node->flags.f.b0 && entry->flags.mode == 1 && state->anim_done) {
        MapObj_SetAnimFrame(area, index, 0, 0x80, 0.0f, 1.0f);
        return;
    }
    MapObj_UpdateIdleAnim(area, dt, index, unused);
}
