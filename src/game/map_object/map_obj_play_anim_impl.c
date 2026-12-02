#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "game/save.h"
#include "game/map_object.h"
#include "game/model.h"

typedef enum {
    AnimationForward,
    AnimationReverse
} AnimationDirection;

/* This caller passes the entry's signed halfword item ID. */
void MapObj_SpawnContainedItem(
        MapObjArea *area, s32 idx, s16 item_id, MapObjEntry *entry, s32 lift);

void MapObj_PlayAnimImpl(s32 area_id, s32 index, s32 reverse) {
    MapObjArea *area;
    MapObjEntry *entry;
    MapObjState *sel_state;
    MapObjState *state;
    MapObjNode *sel_node;
    MdlInst *model;
    MdlInst **handle;
    MapObjNode *node;
    MapObjEntry *sel_entry;

    area = MapObj_Find(area_id);
    if (area != NULL) {
        entry = &area->entries[index];
        state = &area->states[(s32)index];
        node = &area->nodes[entry->node_index];
        if (node->type == 2 && !(state->status)) {
            state->status = 1;
            sel_state = &area->states[index];
            sel_entry = &area->entries[index];
            sel_node = &area->nodes[sel_entry->node_index];
            if ((sel_state->status) && sel_node->flags.f.b3) {
                sel_node = &area->nodes[sel_node->alternate_node_index];
                handle = sel_state->alternate_model;
            } else {
                handle = sel_state->model;
            }
            model = *handle;
            if (sel_node->flags.f.b2) {
                MapObj_SetAnimFrame(area, index, 1,
                        (u8)(reverse ? AnimationReverse : AnimationForward), 0.0f, 1.0f);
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
            state->refresh_frames = 2;
            if (MapState_GetField(area_id, index) == 0) {
                MapObj_SpawnContainedItem(area, index, entry->item_id, entry, 0);
            }
            MapState_SetField(area_id, index, 1);
        }
    }
}
