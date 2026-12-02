#include "game/map_object_records.h"
#include "game/map_object.h"

void Trap_Update(MapObjArea *area, s32 index, f32 dt, f32 x) {
    MapObjEntry *placement;
    MapObjState *object;
    MapObjNode *definition;
    MdlFrame *frame;
    f32 scaleX, scaleZ, horizontalScale;
    f32 radius;

    placement = &area->entries[index];
    object = &area->states[index];
    definition = &area->nodes[placement->node_index];
    frame = Mdl_GetFrameData(object->model);
    if (object->b26) {
        Trap_UpdateIdle(area, index, dt, x);
        return;
    }
    scaleX = (1.0f / 4096.0f) * u2f(placement->scale_x);
    scaleZ = (1.0f / 4096.0f) * u2f(placement->scale_z);
    horizontalScale = scaleX < scaleZ ? scaleZ : scaleX;
    radius = u2f(definition->unk_0E);
    /* The f32 cast preserves the retail multiply operand order in MWCC. */
    if (MapObj_IsActorNear(
                &frame->bones[1].m.m[3], definition->unk_13.f.b3, radius * (f32)horizontalScale)) {
        if (!object->b22) {
            object->b22 = 1;
            MapObj_SetAnimFrame(area, index, 0xB, 0, 0.0f, 1.0f);
            return;
        }
    } else {
        object->b22 = 0;
    }
    if (definition->flags.f.b0 && placement->flags.mode == 1 && object->b4) {
        MapObj_SetAnimFrame(area, index, 0, 0x80, 0.0f, 1.0f);
        return;
    }
    Trap_SetState(area, dt, index, x);
}
