#include "common.h"
#include "game/model.h"
#include "game/map_object_records.h"

void MapObj_ResetBones(MapObjArea *area) {
    s32 i;
    MapObjState *state;
    MapObjNode *node;
    MdlInst **handle;

    for (i = 0; i < area->entry_count; i++) {
        state = &area->states[i];
        node = &area->nodes[area->entries[i].node_index];
        if (state->status && node->flags.f.b3) {
            handle = state->alternate_model;
        } else {
            handle = state->model;
        }
        Mdl_CopyOtherFrame(handle);
    }
}
