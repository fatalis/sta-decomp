#include "sdk/string.h"
#include "game/entity.h"
#include "game/map_object.h"

static inline MapObjNode *MapObj_HitNodeInline(MapObjArea *area, s32 index) {
    MapObjState *states = area->states;
    MapObjEntry *entries = area->entries;
    MapObjNode *nodes = area->nodes;
    MapObjState *state = &states[index];
    MapObjEntry *entry = &entries[index];
    u8 status = state->status;
    MapObjNode *node = &nodes[entry->node_index];

    if (status && node->flags.f.b3) {
        return &nodes[node->alternate_node_index];
    }

    return node;
}

s32 MapObj_Hit(Attack *attack, CollHit *hit) {
    s32 area_id;
    s32 index;
    MapObjNode *node;
    MapObjArea *area;
    MapObjEntry *hit_entry;
    MapObjArea *cur_area;
    MapObjEntry *entry;
    u16 resistance[8];
    MapObjMsg event;

    hit_entry = hit->entry;
    if (hit_entry != NULL) {
        if (hit->state != NULL) {
            area = hit->object;
            area_id = area->id;
            index = hit_entry - area->entries;
            node = MapObj_HitNodeInline(area, index);
            if (node->type != 2) {
                return 0;
            }

            if (hit->state->status) {
                return 0;
            }

            memset(resistance, 0, sizeof(resistance));
            resistance[1] = node->resistance[0];
            resistance[2] = node->resistance[1];
            resistance[3] = node->resistance[2];
            resistance[5] = node->resistance[3];
            resistance[6] = node->resistance[4];
            resistance[7] = node->resistance[5];
            if (Combat_SumDamage(attack->hit.damage, resistance) >= node->threshold) {
                MapObj_TriggerEx(area_id, index, 0);
                cur_area = MapObj_Find(area_id);
                if (cur_area != NULL) {
                    entry = &cur_area->entries[(u32)index];
                    if (entry->id % 100) {
                        memset(&event, 0, sizeof(event));
                        event.type = TRIGGER_HIT;
                        event.a = entry->id % 100;
                        event.b = area_id;
                        event.c = index;
                        Event_CheckTrigger(&event);
                    }
                }

                return 1;
            }
        }
    }

    return 0;
}
