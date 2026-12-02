#include "game/gfx.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/fx.h"
#include "game/math.h"
#include "game/player.h"
#include "game/map_object.h"
#include "game/effect.h"
#include "game/map.h"
#include "game/model.h"

void MapObj_DrawAll(MapObjArea *o, s32 (*cb)(MdlInst **, MdlDrawMode), u32 m1, u32 m0, s16 sel) {
    s32 i;
    MdlInst *hh;
    MdlRes *s7;
    MapObjNode *c;
    MdlFrame *s3;
    MdlInst **h;
    MapFog *s2;
    MapObjState *b;
    MapObjEntry *a;
    s32 k;
    MdlLights *src;
    MdlDrawMode key;
    Mtx m;
    Vec v;
    Vec q;
    Vec v2;
    MdlLights buf;

    for (i = 0; i < o->entry_count; i++) {
        a = &o->entries[i];
        b = &o->states[i];
        c = &o->nodes[a->node_index];
        if (b->status && c->flags.f.b3) {
            c = &o->nodes[c->alternate_node_index];
            h = b->alternate_model;
        } else {
            h = b->model;
        }
        hh = *h;
        key.w = c->draw_mode.w;
        if (b->sfx != NULL) {
            Sfx_SetFlag(b->sfx, 0);
        }
        b->drawn = 0;
        if (!b->b19) {
            continue;
        }
        if (c->id == 0xFFFF) {
            continue;
        }
        if (sel == -1) {
            if (!(m0 & (1 << a->group))) {
                continue;
            }
        } else if (!(m1 & (1 << a->group))) {
            continue;
        }
        if (b->alpha < 1.0f) {
            key.depth_sort = 1;
            key.blend.translucent = 1;
        }
        if (cb(h, key) != 0) {
            continue;
        }
        if (b->sfx != NULL) {
            Sfx_SetFlag(b->sfx, 1);
        }
        b->drawn = 1;
        s7 = *hh->res;
        s3 = Mdl_GetFrameData(h);
        if (a->flags.b1) {
            Map_BuildNodeMatrix(&m, (MapTransform *)a);
            Player_GetPosB(&v);
            sceVu0AddVector(&m.m[3], &m.m[3], &v);
            m.m[3].w = 1.0f;
            sceVu0CopyMatrix(b, &m);
        }
        s2 = NULL;
        if (a->flags.b5) {
            s2 = Map_FindFog(o, a->fog_id);
        }
        if (s2 != NULL) {
            Light_CopyColor(&q, &s2->range);
            Fog_SetReg(&q, &s2->color);
        } else {
            Fog_ApplyDefault();
        }
        sceVu0CopyVector(&v2, &s7->center);
        v2.w *= b->unk_60;
        k = a->light_index;
        if (b->light_index != 0xFF) {
            k = (s8)b->light_index;
        }
        if ((s8)k == -1) {
            src = &glow_init_bss_0030D0E0;
        } else {
            src = &o->lights[(s8)k];
        }
        if (c->flags.f.b5) {
            s3->lights = *src;
            if (b->alpha < 1.0f) {
                Mdl_ScaleLightAlpha(&s3->lights, b->alpha);
            }
            Mdl_DrawLitWrap(s3, NULL, &v2, &s3->bones[1].m, 0, 2);
        } else {
            if (b->alpha < 1.0f) {
                memcpy(&buf, src, 0xA0);
                Mdl_ScaleLightAlpha(&buf, b->alpha);
                src = &buf;
            }
            Mdl_DrawLitWrap(s3, src, &v2, &s3->bones[1].m, 0xC, 0);
        }
        if (key.unk_1_7) {
            Mdl_DrawMeshes(s7, hh, s3, key);
        } else {
            Mdl_DrawMeshesB(s7, hh, s3, key);
        }
        o->objects_drawn++;
        GsPkt_CloseChain();
    }
}

u8 MapObj_GetMaterial(MapObjArea *area, MapObjEntry *entry) {
    if ((area == NULL) || (entry == NULL)) {
        return 0;
    }
    return ((MapObjNode *)((u8 *)area->nodes + entry->node_index * sizeof(MapObjNode)))->unk_13.b &
           7;
}
