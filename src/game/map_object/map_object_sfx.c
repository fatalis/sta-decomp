#include "m2c.h"
#include "game/map.h"
#include "game/map_object.h"
#include "game/effect.h"

typedef struct {
    s32 id;
    u8 pad[0x154];
    u8 *p;
} Obj_MapObj_GetSfxMatrix;

static inline s32 isActiveSfxSlot(MapObjArea **slot) {
    s32 active;

    if (slot != NULL) {
        active = ((*slot)->flags.b & 1) != 0;
    } else {
        active = 0;
    }
    return active;
}

static inline MapObjArea **getMapAreaSlot(s32 index) {
    return ((MapObjArea ***)&map_areas)[index];
}

static inline MapObjArea *findSfxArea(s32 id) {
    MapObjArea **slot = getMapAreaSlot(0);
    MapObjArea *area = NULL;

    if (isActiveSfxSlot(slot) && (*slot)->id == id) {
        area = *slot;
    }
    if (isActiveSfxSlot(slot = getMapAreaSlot(1)) && (*slot)->id == id) {
        area = *slot;
    }
    return area;
}

static inline s32 findSfxIndex(MapObjArea *area, s32 key) {
    s32 i;

    if (area == NULL) {
        return -1;
    }
    for (i = 0; i < area->sfx_count; i++) {
        if (key == area->sfx_entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetSfxMatrix(s32 id, s32 key, Mtx *matrix) {
    s32 index;
    MapObjArea *area;

    area = findSfxArea(id);
    index = findSfxIndex(findSfxArea(id), key);
    if (area != NULL && index != -1) {
        Sfx_SetMatrixOrAim(area->sfx_slots[index].effect, matrix);
    }
}

void MapObj_GetSfxMatrix(s32 id, s32 key, Mtx *matrix) {
    s32 index;
    MapObjArea *area;

    area = findSfxArea(id);
    index = findSfxIndex(findSfxArea(id), key);
    if (area != NULL && index != -1) {
        Sfx_GetMatrix(area->sfx_slots[index].effect, (f32(*)[4])matrix);
    }
}

static inline s32 ok_MapObj_SetSfxFlag(MapObjArea **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->flags.b & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline MapObjArea *find_MapObj_SetSfxFlag(s32 id) {
    MapObjArea **c = ((MapObjArea ***)&map_areas)[0];
    MapObjArea *r = 0;

    if (ok_MapObj_SetSfxFlag(c) && (*c)->id == id) {
        r = *c;
    }
    if (ok_MapObj_SetSfxFlag(c = ((MapObjArea ***)&map_areas)[1]) && (*c)->id == id) {
        r = *c;
    }
    return r;
}

static inline s32 lookup_MapObj_SetSfxFlag(MapObjArea *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->sfx_count; i++) {
        if (key == c->sfx_entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetSfxFlag(s32 id, s32 key, s32 a2) {
    s32 idx;
    MapObjArea *t;

    t = find_MapObj_SetSfxFlag(id);
    idx = lookup_MapObj_SetSfxFlag(find_MapObj_SetSfxFlag(id), key);
    if (t != 0 && idx != -1) {
        MapSfxSlot *s = &t->sfx_slots[idx];

        s->b1 = 1;
        Sfx_SetFlag(s->effect, (int)(a2));
    }
}

static inline s32 IS(MapObjArea **p) {
    if (p != NULL) {
        return (((MapObjArea *)*p)->flags.b & 1) != 0;
    } else {
        return 0;
    }
}

static inline s32 IS2(MapObjArea **p) {
    s32 r = 0;

    if (p != NULL) {
        r = (((MapObjArea *)*p)->flags.b & 1) != 0;
    }
    return r;
}

s32 MapObj_SetBgColor(s32 arg0, f32 a, f32 b, f32 c, f32 d) {
    MapObjArea *v0 = NULL;
    s32 v1;

    if (map_areas[0] != NULL) {
        v1 = ((*map_areas[0])->flags.b & 1) != 0;
    } else {
        v1 = 0;
    }
    if (v1 != 0) {
        if ((*map_areas[0])->id == arg0) {
            v0 = *map_areas[0];
        }
    }
    v1 = map_areas[1] ? ((*map_areas[1])->flags.b & 1) != 0 : 0;
    if (v1 != 0) {
        if ((*map_areas[1])->id == arg0) {
            v0 = *map_areas[1];
        }
    }
    if (v0 == NULL) {
        return -1;
    }
    v0->sys->bg_color[0] = a;
    v0->sys->bg_color[1] = b;
    v0->sys->bg_color[2] = c;
    v0->sys->bg_color[3] = d;
    return 1;
}

static inline s32 isAct_MapObj_GetSfxMatrix(MapObjArea **p) {
    if (p != NULL) {
        return ((*p)->flags.b & 1) != 0;
    }
    return 0;
}

static inline MapObjArea *findObj_MapObj_GetSfxMatrix(s32 id) {
    MapObjArea *r = NULL;

    if (isAct_MapObj_GetSfxMatrix(map_areas[0]) && (*map_areas[0])->id == id) {
        r = *map_areas[0];
    }
    if (isAct_MapObj_GetSfxMatrix(map_areas[1]) && (*map_areas[1])->id == id) {
        r = *map_areas[1];
    }
    return r;
}

s32 MapObj_GetBgColor(s32 id, f32 *a, f32 *b, f32 *c, f32 *d) {
    MapObjArea *o = findObj_MapObj_GetSfxMatrix(id);

    if (o == NULL) {
        return -1;
    }
    *a = o->sys->bg_color[0];
    *b = o->sys->bg_color[1];
    *c = o->sys->bg_color[2];
    *d = o->sys->bg_color[3];
    return 1;
}

static inline s32 isAct_MapObj_SetNodeFlag(MapObjArea **p) {
    if (p != NULL) {
        return ((*p)->flags.b & 1) != 0;
    }
    return 0;
}

static inline MapObjArea *findObj_MapObj_SetNodeFlag(s32 id) {
    MapObjArea *r = NULL;

    if (isAct_MapObj_SetNodeFlag(map_areas[0]) && (*map_areas[0])->id == id) {
        r = *map_areas[0];
    }
    if (isAct_MapObj_SetNodeFlag(map_areas[1]) && (*map_areas[1])->id == id) {
        r = *map_areas[1];
    }
    return r;
}

static inline MapPart *findE(MapObjArea *obj, s32 key) {
    s32 i;

    if (obj == NULL) {
        return NULL;
    }
    for (i = 0; i < obj->part_count; i++) {
        if (key == obj->parts[i].id) {
            return &obj->parts[i];
        }
    }
    return NULL;
}

s32 MapObj_SetNodeFlag(s32 arg0, s32 arg1, s8 arg2) {
    MapPart *e = findE(findObj_MapObj_SetNodeFlag(arg0), arg1);

    if (e == NULL) {
        return -1;
    }
    e->unk_21 = arg2;
    return 1;
}

static inline s32 idx(s32 *out) {
    MapObjArea *o;

    if (player_sbss_002022BC != NULL) {
        o = (MapObjArea *)*(s32 *)player_sbss_002022BC;
    } else {
        return -1;
    }
    if (player_sbss_002022BC == NULL) {
        if (out) {
            *out = -1;
        }
        return -1;
    }
    if (out) {
        *out = o->id;
    }
    if (o->unk_AC) {
        return o->unk_AC - o->parts;
    }
    return -1;
}

s32 MapObj_GetCount(int *out) {
    MapObjArea *o;
    s32 i;

    if (player_sbss_002022BC != NULL) {
        o = *player_sbss_002022BC;
    } else {
        return -1;
    }
    i = idx(out);
    if (i == -1) {
        return -1;
    } else {
        return o->parts[i].id;
    }
}

static inline s32 cur(MapObjArea **pp, MapObjArea *x, s32 *out) {
    if (pp == 0) {
        if (out) {
            *out = -1;
        }
        return -1;
    }
    if (out) {
        *out = x->id;
    }
    if (x->unk_B0) {
        return x->unk_B0 - x->entries;
    }
    return -1;
}

s32 MapObj_GetCountB(s32 *out) {
    MapObjArea *x;
    s32 i;

    if (player_sbss_002022BC) {
        x = *player_sbss_002022BC;
    } else {
        return -1;
    }
    i = cur(player_sbss_002022BC, x, out);
    if (i == -1) {
        return -1;
    }
    return x->entries[i].id;
}
