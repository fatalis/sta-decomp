#include "game/map.h"
#include "game/map_object.h"
#include "sdk/string.h"
#include "game/save.h"
#include "game/script.h"

void MapObj_SpawnContainedItem(
        MapObjArea *area, s32 idx, s32 item_id, MapObjEntry *entry, s32 lift);

s32 MapObj_UseItem(s16 item_id) {
    MapObjMsg msg;
    MapObjEntry *entry;
    MapObjArea *area;
    s32 i;
    s32 slot;
    s32 obj_id;
    s32 result;
    s32 taken;
    s32 area_id;
    MapObjArea ***handle;

    handle = map_areas;
    result = 0;
    slot = 0;
    do {
        if (*handle != NULL) {
            area = **handle;
            if (area != NULL) {
                for (i = 0; i < area->entry_count; i++) {
                    entry = &area->entries[i];
                    if (area->states[i].b25 == 0 && MapObj_CheckFacing(area, i) != 0) {
                        obj_id = entry->id % 100;
                        area_id = area->id;
                        if (obj_id == 0) {
                            taken = 0;
                        } else {
                            trigger_item[0] = item_id;
                            memset(&msg, 0, sizeof(msg));
                            msg.type = TRIGGER_ITEM;
                            msg.a = obj_id;
                            msg.b = area_id;
                            msg.c = i;
                            taken = Event_CheckTrigger(&msg);
                        }

                        result |= taken;
                    }
                }
            }
        }

        slot++;
        handle++;
    } while (slot < 2);

    return result;
}

s32 MapObj_Interact(void) {
    MapObjMsg msg;
    MapObjNode *node;
    MapObjArea ***handle;
    MapObjArea *area;
    s32 i;
    s32 slot;
    MapObjEntry *entry;
    MapObjState *state;
    s32 obj_id;
    s32 area_id;

    handle = map_areas;
    slot = 0;
    do {
        if (*handle != NULL) {
            area = **handle;
            if (area != NULL) {
                for (i = 0; i < area->entry_count; i++) {
                    entry = &area->entries[i];
                    state = &area->states[i];
                    node = &area->nodes[entry->node_index];
                    if (state->b25 == 0 && MapObj_CheckFacing(area, i) != 0) {
                        if (node->type == 1 && entry->flags.b6 == 1 && !state->b22) {
                            MapObj_SetAnimFrame(area, i, 11, 0, 0.0f, 1.0f);
                            state->b22 = 1;
                            MapState_SetField(area->id, i, 1);
                        } else if (node->type == 3 && !state->b21) {
                            MapObj_SetAnimFrame(area, i, 10, 0, 0.0f, 1.0f);
                            state->b21 = 1;
                            MapState_SetField(area->id, i, 1);
                            MapObj_SpawnContainedItem(area, i, entry->item_id, entry, 1);
                        }

                        obj_id = entry->id % 100;
                        area_id = area->id;
                        if (obj_id != 0) {
                            memset(&msg, 0, sizeof(msg));
                            msg.type = TRIGGER_OPEN;
                            msg.a = obj_id;
                            msg.b = area_id;
                            msg.c = i;
                            Event_CheckTrigger(&msg);
                        }
                    }
                }
            }
        }

        slot++;
        handle++;
    } while (slot < 2);

    return 0;
}
