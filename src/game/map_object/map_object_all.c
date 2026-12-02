#include "game/core.h"
#include "game/effect.h"
#include "game/collision.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"
#include "game/map.h"
#include "game/math.h"
#include "game/save.h"
#include "game/player.h"
#include "game/model.h"
#include "game/map_object.h"

static void MapObj_InitAnim(MapObjArea *o, u32 i);
void MapObj_SpawnContainedItem(MapObjArea *c, s32 f, s32 id, MapObjEntry *m, s32 lift);
s32 Inventory_CountItem(s16, s32);
void ItemObj_SpawnFromMap(MapObjArea **, s32, Vec *, Vec *, u16);

void MapObj_UpdateAll(MapObjArea *o, f32 dt) {
    s32 i;
    MapObjEntry *a;
    MapObjState *b;
    MapObjNode *c;
    MdlInst **h;
    MdlInst *hh;
    MdlRes **x;
    s32 flag;
    MapObjState *b2;
    MapObjEntry *a2;
    MdlFrame *sk;
    f32 r;
    u8 t;
    u16 id;
    Vec v;
    MapObjState *e;
    MapObjEntry *e30;
    MapObjNode *base;

    for (i = 0; i < o->entry_count; i++) {
        a = &o->entries[i];
        b = &o->states[i];
        flag = 0;
        if (!o->flags.f.b4) {
            MapObj_InitAnim(o, i);
        }
        e = &o->states[i];
        e30 = &o->entries[i];
        base = o->nodes;
        c = &base[e30->node_index];
        if (e->status && c->flags.f.b3) {
            c = &base[c->alternate_node_index];
            h = e->alternate_model;
        } else {
            h = e->model;
        }
        hh = *h;
        x = hh->res;
        sceVu0CopyVector(&hh->unk_30, &o->offset);
        if (o->moved_frames != 0) {
            b->unk_9 = 2;
        }
        MapObj_CheckProximity(a, b, o->id, i);
        switch (c->type) {
        case 0:
            Trap_SetState(o, dt, i, 0.0f);
            break;
        case 1:
            a2 = &o->entries[i];
            b2 = &o->states[i];
            if (b2->b22) {
                break;
            }
            if (a2->flags.b6 == 2) {
                sk = Mdl_GetFrameData(b2->model);
                Player_GetPos(&v);
                if (Vec_DistB(&v, &sk->bones[1].m.m[3]) <= (f32)a2->unk_2A) {
                    MapObj_SetAnimFrame(o, i, 0xB, 0, 0.0f, 1.0f);
                    b2->b22 = 1;
                    MapState_SetField(o->id, i, 1);
                    break;
                }
            }
            Trap_SetState(o, dt, i, 0.0f);
            break;
        case 2:
            Trap_UpdateIdle(o, i, dt, 0.0f);
            break;
        case 3:
            if (!o->states[i].b21) {
                Trap_SetState(o, dt, i, 0.0f);
            }
            break;
        case 4:
            Trap_Update(o, i, dt, 0.0f);
            break;
        case 5:
            if (!o->states[i].b27) {
                Trap_SetState(o, dt, i, 0.0f);
            }
            break;
        }
        if ((a->unk_25.f.b0 || (!a->unk_25.f.b0 && b->b19 && b->drawn)) &&
                (*x)->motion_count != 0 && b->b2) {
            r = Mdl_GetMotionLength(*x, hh->motion);
            hh->prev_frame = hh->frame;
            if (b->b5) {
                hh->frame -= dt * hh->unk_14;
            } else {
                hh->frame += dt * hh->unk_14;
            }
            t = b->b4;
            if (!t && b->b19) {
                flag = 1;
            }
            if (b->b3) {
                if (b->b5) {
                    if (hh->frame < 0.0f) {
                        hh->frame = hh->frame + r;
                    }
                } else {
                    if (!(hh->frame <= r)) {
                        hh->frame = hh->frame - r;
                    }
                }
            } else {
                if (t) {
                    b->b2 = 0;
                }
                if (b->b5) {
                    if (hh->frame < 0.0f) {
                        hh->frame = 0.0f;
                        b->b4 = 1;
                    }
                } else {
                    if (!(hh->frame <= r)) {
                        hh->frame = r;
                        b->b4 = 1;
                    }
                }
            }
            Mdl_AnimateWrap(hh, hh->motion, hh->frame);
            b->unk_9 = 2;
        }
        if (b->unk_9) {
            Mdl_UpdateBoneMatricesCur(hh, b);
            b->unk_9--;
        }
        if (flag) {
            map_object_all_sbss_002022D4 = o;
            Mdl_RunMotionEvents(hh, hh->motion, hh->frame, hh->prev_frame, Trap_Attack);
        }
        sk = Mdl_GetFrameData(h);
        if (!b->b20 && b->b19 && !b->status && c->flags.f.b6) {
            sceVu0CopyVector(&b->unk_70, &c->unk_20);
            b->unk_70.w = 1.0f;
            sceVu0ApplyMatrix(&b->unk_70, &sk->bones[1].m, &b->unk_70);
            b->unk_70.w = c->unk_20.w * b->unk_60;
        }
        if (!o->flags.f.b4 && a->flags.b4 && (id = c->unk_08) != 0) {
            if (Sfx_IsLoaded(id)) {
                b->sfx = (void *)Sfx_Spawn(c->unk_08, 0, 0, 0);
            } else {
                b->sfx = Sfx_SpawnFromStam(c->unk_08, (*o->res)->file, o->sfx_list, 0, 0, 0);
            }
        }
        if (b->sfx != 0) {
            if (c->unk_02 < (*x)->mesh_count) {
                Sfx_SetTransform(b->sfx, &sk->bones[c->unk_02 + 1].m);
            } else {
                Sfx_SetTransform(b->sfx, &sk->bones[1].m);
            }
        }
    }
    o->flags.f.b4 = 1;
}

static void MapObj_InitAnim(MapObjArea *o, u32 i) {
    MapObjNode *t;
    MdlInst *s;
    MdlInst **m;
    s32 r;
    MapObjState *e;
    MapObjEntry *ent;
    s32 mode;
    MdlRes **res;

    ent = &o->entries[i];
    e = &o->states[i];
    t = &o->nodes[ent->node_index];
    if (e->status && t->flags.f.b3) {
        t = &o->nodes[t->alternate_node_index];
        m = e->alternate_model;
    } else {
        m = e->model;
    }
    s = *m;
    res = s->res;
    if ((t->flags.b & 1) && (*res)->motion_count != 0) {
        mode = ent->flags.mode;
        if (mode == 1) {
            MapObj_SetAnimFrame(o, i, 0, 0x80, 0.0f, 1.0f);
        } else if (mode == 2) {
            MapObj_SetAnimFrame(o, i, 0, 0, 0.0f, 1.0f);
            e->b23 = 1;
        }
    }
    r = MapState_GetField(o->id, i);
    switch (t->type) {
    case 0:
        break;
    case 1:
        if (r & 1) {
            MapObj_SetAnimFrame(o, i, 0xB, 1, 0.0f, 1.0f);
            e->b22 = 1;
        }
        break;
    case 2:
        if (r & 1) {
            MapObjState *e2;
            MapObjNode *t2;
            MapObjEntry *ent2;

            e->status = 3;
            e->b20 = 1;
            e2 = &o->states[i];
            ent2 = &o->entries[i];
            t2 = &o->nodes[ent2->node_index];
            if (e2->status && t2->flags.f.b3) {
                t2 = &o->nodes[t2->alternate_node_index];
                m = e2->alternate_model;
            } else {
                m = e2->model;
            }
            s = *m;
            MapObj_SetAnimFrame(o, i, 1, 1, 0.0f, 1.0f);
            if (t2->flags.f.b7) {
                e->b19 = 0;
            }
            if (!(r & 2)) {
                MapObj_SpawnContainedItem(o, i, ent->item_id, ent, 0);
            }
        }
        break;
    case 3:
        if (r & 1) {
            MapObj_SetAnimFrame(o, i, 0xA, 1, 0.0f, 1.0f);
            e->b21 = 1;
            if (!(r & 2)) {
                MapObj_SpawnContainedItem(o, i, ent->item_id, ent, 1);
            }
        }
        break;
    case 4:
        e->b22 = 0;
        break;
    case 5:
        if (r & 1) {
            MapObj_SetAnimFrame(o, i, 0xA, 1, 0.0f, 1.0f);
            e->b27 = 1;
        }
        break;
    }
    if (e->b2) {
        Mdl_AnimateSel(s, s->motion, !(sfx_all_sbss_00201F2C != 0), s->frame);
        Mdl_ResetBones(m);
    }
    e->unk_9 = 2;
}

void MapObj_SpawnContainedItem(MapObjArea *c, s32 f, s32 id, MapObjEntry *m, s32 lift) {
    s32 k;
    Vec a;
    Vec b;
    Vec d;

    k = -1;
    if ((s16)id <= 0 || !((s16)id < 0x400)) {
        return;
    }
    if (map_areas[0] && *map_areas[0] && *map_areas[0] == c) {
        k = 0;
    }
    if (map_areas[1] && *map_areas[1] && *map_areas[1] == c) {
        k = 1;
    }
    if (k == -1) {
        return;
    }
    if (!Inventory_CountItem(id, 0)) {
        return;
    }
    Map_DecodeTransform((MapTransform *)m, &a, &b, &d);
    if (lift) {
        a.y -= 20.0f;
    }
    ItemObj_SpawnFromMap(map_areas[k], id, &a, &b, f);
}

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void MapObj_Create(MdlPool *a0, MapObjArea *o, s32 a2) {
    Vec v0;
    Vec v1;
    Vec v2;
    MdlRes ***A[256];
    u32 *B[256];
    s32 *C[256];
    s32 i;
    MapObjEntry *s;
    s32 k;
    MapObjState *e;
    MapObjNode *t;
    s16 id;

    if (a2) {
        for (i = 0; i < o->animation_count; i++) {
            A[i] = &o->animations[i].res;
            B[i] = &o->animations[i].count;
            C[i] = &o->animations[i].motion_offset;
        }
        Tex_LoadAnimated(a0, (*o->res)->file, A, B, C);
        for (i = 0; i < o->animation_count; i++) {
            Mdl_SetTextures(**A[i], o->file, 0);
        }
    }
    for (i = 0; i < o->entry_count; i++) {
        s = &o->entries[i];
        e = &o->states[i];
        t = &o->nodes[s->node_index];
        id = s->node_index;
        e->unk_48 = Frame_IncCounter();
        e->unk_4C = t->threshold;
        e->b6 = t->flags.f.b1;
        e->b7 = t->flags.f.b2;
        e->b8 = t->flags.f.b3;
        e->light_index = 0xFF;
        e->b19 = 1;
        e->unk_9 = 2;
        e->alpha = 1.0f;
        Map_DecodeTransform((MapTransform *)s, &v0, &v1, &v2);
        Mtx_Compose(e, &v0, &v1, &v2);
        e->unk_60 = MAX(MAX(v2.x, v2.y), v2.z);
        e->model = Mdl_CreateInstance(a0, o->animations[id].res, -1, -1);
        (*e->model)->b2 = 0;
        for (k = 0; k < 2; k++) {
            sfx_all_sbss_00201F2C = k;
            Mdl_UpdateBoneMatricesCur(*e->model, e);
        }
        if (t->flags.f.b3 && o->nodes[t->alternate_node_index].id < o->animation_count) {
            e->alternate_model = Mdl_CreateInstance(
                    a0, o->animations[o->nodes[t->alternate_node_index].id].res, -1, -1);
            (*e->alternate_model)->b2 = 0;
            for (k = 0; k < 2; k++) {
                sfx_all_sbss_00201F2C = k;
                Mdl_UpdateBoneMatricesCur(*e->alternate_model, e);
            }
        }
    }
}

MapObjArea *map_object_all_sbss_002022D4;
