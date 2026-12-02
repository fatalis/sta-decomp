#include "game/map.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/map_object.h"
#include "game/item.h"

Obj3D *MapObj_SearchFacingCorpse(void) {
    MapObjArea *area;
    s32 i;
    s32 slot;
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlFrame *frame;
    Obj3D *item;
    Vec rot;
    MapObjArea ***handle;

    for (slot = 0, handle = &map_areas[0]; slot < 2; slot++, handle++) {
        if (*handle == NULL) {
            continue;
        }

        area = **handle;
        if (area == NULL) {
            continue;
        }

        for (i = 0; i < area->entry_count; i++) {
            entry = &area->entries[i];
            state = &area->states[i];
            node = &area->nodes[entry->node_index];
            frame = Mdl_GetFrameData(state->model);
            if (node->type != 5) {
                continue;
            }

            if (state->b25) {
                continue;
            }

            if (!MapObj_CheckFacing(area, i)) {
                continue;
            }

            if (!state->b27) {
                MapObj_SetAnimFrame(area, i, 10, 0, 0.0f, 1.0f);
                state->b27 = 1;
                MapState_SetField(area->id, i, 1);
            }

            if (MapState_GetField(area->id, i) & 2) {
                Msg_ShowById(MSG_IT_IS_DEAD);

                return NULL;
            }

            if (!Inventory_CanObtain(entry->item_id, 0)) {
                Msg_ShowById(MSG_IT_IS_DEAD);

                return NULL;
            }

            if (!Inventory_CanCarry(entry->item_id)) {
                Msg_ShowById(MSG_CANT_CARRY);

                return NULL;
            }

            rot.x = 0.00024414062f * entry->rot_x;
            rot.y = 0.00024414062f * entry->rot_y;
            rot.z = 0.00024414062f * entry->rot_z;
            rot.w = 0.0f;
            item = ItemObj_SpawnAt(entry->item_id, &frame->bones[1].m.m[3], &rot);
            if (item == NULL) {
                return NULL;
            }

            item->area = map_areas[slot];
            item->slot = i;
            item->opts.f.spawned = 1;

            return item;
        }
    }

    return NULL;
}
