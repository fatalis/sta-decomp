#include "common.h"
#include "game/model.h"
#include "game/map_object_records.h"

void MapObj_ResetBones(MapObjArea *p) {
    s32 i;
    MapObjState *e;
    MapObjNode *t;
    MdlInst **m;

    for (i = 0; i < p->entry_count; i++) {
        e = &p->states[i];
        t = &p->nodes[p->entries[i].node_index];
        if (e->status && t->flags.f.b3) {
            m = e->alternate_model;
        } else {
            m = e->model;
        }
        Mdl_ResetBones(m);
    }
}
