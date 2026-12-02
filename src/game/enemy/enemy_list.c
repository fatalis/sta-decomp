#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/model.h"
#include "game/map_object_records.h"
#include "game/mdl.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/math.h"
#include "game/item.h"
#include "game/entity.h"
#include "game/player.h"
#include "game/texture.h"

typedef Bits8 Bits;
typedef void (*Fn)(Actor *, f32);

extern EnemyDataEntry enemy_data_tbl_004A43B0[];
extern EnemyDataEntry enemy_manager_bss_004A43B8[];
extern const f32 enemy_list_rodata_001FD914[];
extern const f32 enemy_list_rodata_001FD918[];
extern Vec enemy_list_data_001F37A0;
extern f32 enemy_list_sdata_00201DAC;
extern const f32 D_001FD91C[];

const f32 enemy_list_rodata_001FD910[0x10] = { 128.0f, 0.0f, 128.0f, 100.0f, 0.0f, 0.0f, 0.0f,
    100.0f, 128.0f, 128.0f, 128.0f, 100.0f, 128.0f, 128.0f, 0.0f, 100.0f };

const f32 D_001FD950[0x4] = { 0.3f, 0.4f, 0.3f, 0.3f };

extern s32 enemy_list_data_001F33A0[0x100];

void Enemy_InitBody(Actor *a0);
void Enemy_SetVisible(Actor *arg0, s32 arg1, s32 arg2);
void *ItemObj_Drop(void *, s16, void *, void *, s32, s32);

/* .bss */
ActorList enemy_list_bss_004A4570;
struct MdlPool *enemy_list_sbss_00202280;
s32 enemy_list_sbss_0020227C;
struct MemPool *enemy_list_sbss_00202278;
s32 enemy_list_sbss_00202274;

void EnemyMgr_Init(void) {
    s32 i;

    if (enemy_mgr_update_sdata_00201DA8 != -1 &&
            *(volatile s32 *)&enemy_manager_bss_004A43B8[enemy_mgr_update_sdata_00201DA8].key !=
                    0) {
        Task_RunWrap(enemy_manager_bss_004A43B8[enemy_mgr_update_sdata_00201DA8].key);
        enemy_manager_bss_004A43B8[enemy_mgr_update_sdata_00201DA8].key = 0;
    }
    enemy_mgr_update_sdata_00201DA8 = -1;
    Task_Register(EnemyMgr_Update);
    memset(enemy_data_tbl_004A43B0, 0, 0x1B8);
    for (i = 10; i >= 0; i--) {
        enemy_data_tbl_004A43B0[i].key = -1;
    }
    enemy_mgr_update_sdata_00201DA8 = -1;
}

Actor *ActorList_GetCount(void) {
    return enemy_list_bss_004A4570.unk_308;
}

Actor *ActorList_SetCount(Actor *arg0) {
    Actor *temp_2;

    temp_2 = enemy_list_bss_004A4570.unk_308;
    enemy_list_bss_004A4570.unk_308 = arg0;
    return temp_2;
}

Actor *ActorList_Next(s32 *it) {
    Actor *r;
    s32 i;
    Actor **o;

    i = *it;
    r = 0;
    while (i < 0x81) {
        o = enemy_list_bss_004A4570.handles[0x80 - i];
        i++;
        if (o != 0 && (*o)->unk_5A0.f.b0 && (*o)->unk_5A0.f.b2 &&
                (u8)Enemy_Get5B2b3((void *)(*o)) == 0) {
            r = *o;
            break;
        }
    }
    *it = i;
    return r;
}

Actor **ActorList_AllocSlot(void) {
    s32 i;
    Actor ***p;

    i = enemy_list_sbss_00202274;
    if (i >= 0x81) {
        return NULL;
    }
    goto setup;
body:
    if (*p != NULL && ((**p)->unk_5A0.f.b0 || (**p)->unk_5A0.f.b1)) {
        enemy_list_sbss_00202274 = i + 1;
        return enemy_list_bss_004A4570.handles[i];
    }
    p++;
    i++;
cond:
    if (i < 0x81) {
        goto body;
    }
    return NULL;
setup:
    p = &enemy_list_bss_004A4570.handles[i];
    goto cond;
}

Actor **ActorList_FindFree(void) {
    s32 i;
    Actor ***p;

    enemy_list_sbss_00202274 = 0;
    for (i = 0, p = enemy_list_bss_004A4570.handles; i < 0x81; i++, p++) {
        if (*p && (((**p)->unk_5A0.b & 1) || (**p)->unk_5A0.f.b1)) {
            enemy_list_sbss_00202274 = i + 1;
            return enemy_list_bss_004A4570.handles[i];
        }
    }
    return NULL;
}

Actor *ActorList_NextTargetable(void) {
    s32 i = enemy_list_sbss_00202274;
    Actor ***p;

    if (!(i < 0x81)) {
        return NULL;
    }
    goto setup;
body:
    if (*p && ((**p)->unk_5A0.b & 1) && (**p)->unk_5A0.f.b2) {
        enemy_list_sbss_00202274 = i + 1;
        return *enemy_list_bss_004A4570.handles[i];
    }
    p++;
    i++;
cond:
    if (!(i < 0x81)) {
        return NULL;
    }
    goto body;
setup:
    p = &enemy_list_bss_004A4570.handles[i];
    goto cond;
}

Actor *ActorList_NextB(void) {
    s32 i;
    Actor ***p;

    enemy_list_sbss_00202274 = 0;
    for (i = 0, p = enemy_list_bss_004A4570.handles; i < 0x81; i++, p++) {
        if (*p && ((**p)->unk_5A0.b & 1) && (**p)->unk_5A0.f.b2) {
            enemy_list_sbss_00202274 = i + 1;
            return *enemy_list_bss_004A4570.handles[i];
        }
    }
    return NULL;
}

void Actor_TransformRay(Vec *o1, Vec *o2, Mtx *m, Vec *p, Vec *d) {
    Vec a;
    Vec b;
    f32 *wa;
    f32 *wb;
    f32 len;

    sceVu0CopyVector(&a, p);
    wa = &a.w;
    *wa = 1.0f;
    sceVu0CopyVector(&b, d);
    wb = &b.w;
    *wb = 0.0f;
    sceVu0ApplyMatrix(&a, m, &a);
    sceVu0ApplyMatrix(&b, m, &b);
    len = sqrtf(sceVu0InnerProduct(&b, &b));
    sceVu0Normalize(&b, &b);
    *wa = p->w * len;
    *wb = d->w * len;
    sceVu0CopyVector(o1, &a);
    sceVu0CopyVector(o2, &b);
}

void Actor_ClosestOnSegment(Vec *a, Vec *b, Vec *o1, Vec *o2, f32 f) {
    Vec p;
    Vec q;
    Vec d;
    f32 l;

    p.x = a->x;
    p.y = a->y;
    p.z = a->z;
    p.w = 0.0f;
    q.x = b->x;
    q.y = b->y;
    q.z = b->z;
    q.w = 0.0f;
    sceVu0SubVector(&d, &q, &p);
    l = sqrtf(sceVu0InnerProduct(&d, &d));
    sceVu0CopyVector(o1, &p);
    sceVu0Normalize(o2, &d);
    o2->w = l;
    o1->w = f;
}

s32 ActorList_FromHandle(u16 *p) {
    return (s32)enemy_list_bss_004A4570.handles[p[1]];
}

void Enemy_DropItems(Actor *o) {
    ActorReward *r = &o->def->reward;
    s32 i;
    s32 id;
    u16 v;
    Vec a;
    Vec b;

    for (i = 0; i < 4; i++) {
        id = r->drop_item[i];
        v = r->drop_chance[i];
        if (id < 0x400 && v != 0 && Inventory_CountItem(id, 1) && (u32)Rand_Next() % 100 < v) {
            sceVu0CopyVector(&a, &o->body->pos);
            sceVu0CopyVector(&b, &o->body->rot);
            a.y -= 100.0f;
            ItemObj_Drop(o->area, id, &a, &b, 1, 1);
            return;
        }
    }
}

u8 Enemy_GetAttachMatrix(Actor *a, ActorCtl *ctl, Mtx *out) {
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m2;
    sceVu0FMATRIX m3;
    MdlFrame *p;
    u8 i;
    u8 j;
    u8 changed = 0;

    sceVu0CopyMatrix(out, &matrix_from_data_001F2170);
    if (ctl->base->floor_entry != NULL) {
        p = Mdl_GetFrameData(ctl->base->floor_state->model);
        sceVu0CopyMatrix(m1, &ctl->base->floor_matrix);
        sceVu0CopyMatrix(m2, &p->bones[1].m);
        sceVu0CopyMatrix(&ctl->base->floor_matrix, m2);
        if (ctl->base->unk_114 == ctl->base->unk_110) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    if (m1[i][j] != m2[i][j]) {
                        changed = 1;
                    }
                }
            }
            if (changed) {
                sceVu0CopyMatrix(m3, &matrix_from_data_001F2170);
                m3[0][0] = m1[0][0];
                m3[0][1] = m1[1][0];
                m3[0][2] = m1[2][0];
                m3[0][3] = 0.0f;
                m3[1][0] = m1[0][1];
                m3[1][1] = m1[1][1];
                m3[1][2] = m1[2][1];
                m3[1][3] = 0.0f;
                m3[2][0] = m1[0][2];
                m3[2][1] = m1[1][2];
                m3[2][2] = m1[2][2];
                m3[2][3] = 0.0f;
                m3[3][3] = 0.0f;
                sceVu0MulMatrix(out, m2, m3);
                out->m[3].x = m2[3][0] - m1[3][0];
                out->m[3].y = m2[3][1] - m1[3][1];
                out->m[3].z = m2[3][2] - m1[3][2];
                out->m[3].w = 1.0f;
            }
        }
        if (a->id == 0) {
            MapObj_CheckActivate(
                    ctl->base->area, ctl->base->floor_entry - ctl->base->area->entries, 1);
        }
    }
    return changed;
}

void ActorList_TranslateAll(Vec *arg0) {
    s32 i;
    Actor **o;
    Actor ***pp;
    Actor *a;
    ActorBody *t;
    Vec *v;

    pp = enemy_list_bss_004A4570.handles;
    for (i = 0; i < 0x81; i++) {
        o = *pp;
        if (o != NULL) {
            a = *o;
            if ((a->unk_5A0.b & 1) && a->unk_5A0.f.b2) {
                t = a->body;
                sceVu0AddVector(&t->pos, &t->pos, arg0);
                v = &(*o)->body->unk_10;
                sceVu0AddVector(v, v, arg0);
                v = &(*o)->body->ctl.pos;
                sceVu0AddVector(v, v, arg0);
                v = &t->ctl.base->floor_matrix.m[3];
                sceVu0AddVector(v, v, arg0);
                v = &(*o)->body->m.m[3];
                sceVu0AddVector(v, v, arg0);
                Actor_Translate(*o, arg0);
            }
        }
        pp++;
    }
}

static inline f32 lp(f32 a, f32 b, f32 f, f32 u) {
    return f * a + b * u;
}

void Enemy_Draw(Actor *o) {
    MdlDrawMode c;
    MdlDrawMode c3;
    MdlDrawMode c2;
    u32 sv;
    u8 fl;
    MdlRes *x;
    s32 i;
    ActorPartDef *p;
    u8 low;
    MdlInst **h;
    MdlFrame *r;
    ActorPart *ee;
    ActorCtl *b;
    MapObjArea *g;
    ActorBody *e;
    MapPart *a3;
    MapObjEntry *a2;
    MapObjArea **pp;
    MapObjArea *t;
    s32 *tb;
    s32 m1;
    s32 m0;
    s16 sel;
    s16 idx;
    u8 k;
    f32 f;
    f32 u;
    Vec q;
    Vec pv;
    Vec v;
    Vec cv;
    CollSegment m;
    Vec buf;

    fl = 0;
    low = 0;
    sv = game_settings.unk_40_3;
    if (o == NULL) {
        return;
    }
    h = o->body->inst;
    x = *(*h)->res;
    r = Mdl_GetFrameData(h);
    b = &o->body->ctl;
    if (!(*h)->b1) {
        return;
    }
    g = NULL;
    idx = -1;
    if (o->area != NULL) {
        g = *o->area;
        m0 = 0;
        e = b->base;
        a3 = e->floor_part;
        a2 = e->floor_entry;
        m1 = 0;
        if (map_areas[0] != NULL && *map_areas[0] != NULL && *map_areas[0] == e->area) {
            g = e->area;
        }
        if (map_areas[1] != NULL && *map_areas[1] != NULL && *map_areas[1] == e->area) {
            g = e->area;
        }
        tb = g->grp;
        sel = g->unk_8C;
        if (g->unk_8E != -2) {
            sel = g->unk_8E;
        }
        if (sel != -1) {
            m1 = tb[sel];
        }
        if ((pp = player_sbss_002022BC) != NULL && (t = *pp) != NULL && t != g && t->unk_8C != -1) {
            m0 = t->grp[t->unk_8C + 0x20];
        }
        if (sel == -1) {
            if (a3 != NULL) {
                if (!a3->draw_mode.unk_1_5) {
                    return;
                }
                if (a3->unk_24 != 0 && sound_sbss_002022B8 != a3->unk_24) {
                    return;
                }
                if (!(m0 & (1 << a3->group))) {
                    return;
                }
            }
            if (a2 != NULL && !(m0 & (1 << a2->unk_20))) {
                return;
            }
        } else {
            if (a3 != NULL && !(m1 & (1 << a3->group))) {
                return;
            }
            if (a2 != NULL && !(m1 & (1 << a2->unk_20))) {
                return;
            }
        }
        idx = o->unk_4AE;
        if (idx == -1) {
            if (a3 != NULL) {
                idx = a3->unk_21;
            }
            if (a2 != NULL) {
                idx = a2->unk_21;
            }
        }
        if (g != NULL) {
            low = g->sys->flags & 1;
        }
    }
    if (idx == -1 || g == NULL) {
        r->lights = glow_init_bss_0030D0E0;
    } else {
        r->lights = g->lights[idx];
    }
    Enemy_SetVisible(o, 1, 0);
    o->unk_5A1.f.b6 = 1;
    if (low) {
        Mdl_SetLayerForMesh(h, o->def->draw_mode, 0);
        Mdl_DrawLitWrap(r, NULL, &x->center, &r->bones[1].base, 0, 2);
        Light_CopyColor(&v, &o->fog_range);
        Fog_SetReg(&v, &o->fog_color);
        for (i = 0; i < o->unk_78; i++) {
            k = o->unk_9A[1][i];
            if (k == 0xFF) {
                c = o->def->draw_mode;
            } else {
                c = o->part_defs[k]->draw_mode;
            }
            if (Mdl_SetLayerForMesh(h, c, 0)) {
                Mdl_DrawLitWrap(r, NULL, &x->center, &r->bones[1].base, 0, 2);
            }
            if (c.unk_0_2) {
                Mdl_DrawMeshesC(*(*h)->res, *h, r, i, c, 0);
            }
        }
        GsPkt_CloseChain();
    }
    c2 = o->def->draw_mode;
    Mdl_SetLayerForMesh(h, c2, 3);
    Mdl_DrawLitWrap(r, NULL, &x->center, &r->bones[1].base, 0, 2);
    if (Enemy_Get5B5mF(o)) {
        u8 j;
        s32 jj;

        f = Enemy_Get5C4(o);
        j = Enemy_Get5B5b4w2(o);
        if (!(f <= 1.0f)) {
            f = 2.0f - f;
        }
        u = 1.0f - f;
        jj = j;
        q.x = lp(enemy_list_rodata_001FD910[jj * 4], o->fog_color.x, f, u);
        q.y = lp(enemy_list_rodata_001FD914[jj * 4], o->fog_color.y, f, u);
        q.z = lp(enemy_list_rodata_001FD918[jj * 4], o->fog_color.z, f, u);
        q.w = lp(D_001FD91C[jj * 4], o->fog_color.w, f, u);
        pv.x = o->fog_range.x;
        pv.y = o->fog_range.y;
        pv.z = lp(D_001FD950[jj], o->fog_range.z, f, u);
        pv.w = lp(D_001FD950[jj], o->fog_range.w, f, u);
        Light_CopyColor(&pv, &pv);
        Fog_SetReg(&pv, &q);
    } else {
        Light_CopyColor(&pv, &o->fog_range);
        sceVu0CopyVector(&q, &o->fog_color);
        Fog_SetReg(&pv, &q);
    }
    if (Enemy_Get5B7b7(o)) {
        cv = enemy_list_data_001F37A0;
        cv.x *= enemy_list_sdata_00201DAC;
        cv.y *= enemy_list_sdata_00201DAC;
        cv.z *= enemy_list_sdata_00201DAC;
        Mdl_LerpLightColors(&r->lights, &cv, 1.0f);
        enemy_list_sdata_00201DAC -= 0.05f;
        if (enemy_list_sdata_00201DAC < 0.0f) {
            enemy_list_sdata_00201DAC = 1.0f;
        }
        Enemy_Clear5B7b7(o);
    }
    f = Enemy_CalcSpeedScale(o);
    Mdl_ScaleLightAlpha(&r->lights, f);
    if (f < 1.0f) {
        fl = 1;
    }
    for (i = 0; i < o->unk_78; i++) {
        k = o->unk_9A[1][i];
        p = o->part_defs[k];
        if (k == 0xFF) {
            c2 = o->def->draw_mode;
        } else {
            c2 = p->draw_mode;
        }
        c2.depth_sort |= fl;
        if (Mdl_SetLayerForMesh(h, c2, 3)) {
            Fog_SetReg(&pv, &q);
            Mdl_DrawLitWrap(r, NULL, &x->center, &r->bones[1].base, 0, 2);
        }
        if (!c2.unk_0_3) {
            Mdl_DrawMeshesC(*(*h)->res, *h, r, i, c2, fl);
        }
        k = o->unk_9A[2][i];
        p = o->part_defs[k];
        ee = &o->parts[k];
        if (k == 0xFF) {
            continue;
        }
        if (ee->sfx == NULL) {
            continue;
        }
        if (ee->unk_160.f.b2) {
            continue;
        }
        Seg_Init(&m, p, &p->unk_10, p->unk_0.w);
        Sfx_SetLine(ee->sfx, &m);
        Sfx_SetTransform(ee->sfx, &r->bones[i + 1].m);
    }
    GsPkt_CloseChain();
    if (!game_settings.unk_40_6 && !(f <= 0.5f) && x->kagg_count != 0) {
        c3 = c2;
        c3.depth_sort = 0;
        Mdl_SetLayerSimple(c3, 4);
        Player_CopyLightPos((f32 *)&buf);
        Mdl_DrawWithOverlay(*(*h)->res, *h, r, &buf);
        GsPkt_CloseChain();
    }
    game_settings.unk_40_3 = sv;
}

static inline void setb6(Actor *p, s32 v) {
    p->unk_5A1.f.b6 = v;
}

void Enemies_DrawAll(void) {
    Vec v;
    s32 i;
    Actor ***pp;

    if (!game_settings.unk_40_6) {
        GsPkt_SetLayerTop(4);
        ScreenFx_Begin(0x15E, 0x100, 0x100);
        GsPkt_EndLayer();
    }
    i = 0;
    pp = enemy_list_bss_004A4570.handles;
    for (; i < 0x81; i++, pp++) {
        Actor **q = *pp;

        if (q != NULL) {
            Actor *p = *q;

            if (p != NULL && p->id != 0) {
                Enemy_SetVisible(p, 0, 0);
                setb6(p, 0);
                if (!p->unk_5A1.f.b5) {
                    MapObjArea **rr = p->area;
                    MapObjArea *r;

                    if (rr == NULL || (r = *rr) == NULL || !r->flags.f.b3) {
                        u8 f = p->unk_5A0.b;

                        if ((f & 1) && ((u64)((s64)f << 0x3D) >> 0x3F) && Enemy_CanAct(p) != 0) {
                            Enemy_Draw(p);
                        }
                    }
                }
            }
        }
    }
    if (!game_settings.unk_40_6) {
        GsPkt_SetLayerTop(4);
        v.w = (f32)Player_CopyLightPos(0) / 255.0f;
        ScreenFx_Draw(&v);
        GsPkt_EndLayer();
    }
    Mdl_FlushLayer();
}

void Enemies_ResetFlags(void) {
    s32 i;

    for (i = 0; i < 0x81; i++) {
        Actor **p = enemy_list_bss_004A4570.handles[i];

        if (p) {
            Actor *a = *p;

            if (a->unk_5A0.b & 1) {
                s32 j;
                u8 *base = (*a->model)->file->addr;

                a->def = (ActorDef *)(base + a->unk_10);
                a->motions = (ActorMotion *)(base + a->unk_14);
                for (j = 0; j < a->part_count; j++) {
                    a->part_defs[j] = (ActorPartDef *)(base + a->unk_18[j]);
                }
                a->body = *a->body_handle;
                a->parts = (ActorPart *)(a->body + 1);
            }
        }
    }
}

void Enemy_Destroy(s32 a0_in) {
    Actor **a0 = (Actor **)a0_in;
    Actor *p;
    MdlRes **q;
    s32 i;
    ActorBody *s;

    p = *a0;
    q = p->model;
    enemy_list_bss_004A4570.handles[p->slot] = 0;
    {
        u16 v = (*a0)->slot;
        s16 n = enemy_list_bss_004A4570.free_count++;

        enemy_list_bss_004A4570.free_slots[n] = v;
    }
    if (p->body_handle != 0) {
        for (i = 0; i < p->part_count; i++) {
            if (p->parts[i].sfx != NULL) {
                Sfx_Release(p->parts[i].sfx);
            }
        }
        if ((*q)->b4) {
            Tex_ReleaseList((*q)->file);
        }
        if (((s32)p->body->inst) != 0) {
            Mdl_DestroyInstance(enemy_list_sbss_00202280, p->body->inst);
        }
        if (p->unk_49C != 0) {
            Pool_Free(enemy_list_sbss_00202278, (void *)p->unk_49C);
        }
        if (p->script != 0) {
            Pool_Free(enemy_list_sbss_00202278, p->script);
        }
        Pool_Free(enemy_list_sbss_00202278, p->body_handle);
    }
    if (p->def != NULL && (s = p->body) != NULL && p->def->has_effects) {
        for (i = 0; i < 8; i++) {
            if (s->effects[i] != NULL) {
                Sfx_Release(s->effects[i]);
            }
        }
    }
    Sfx_FreeStam(p->sfx_list, 8);
    if (p->data_slot != 0xFF) {
        EnemyMgr_FreeSlot(a0);
    }
    Pool_Free(enemy_list_sbss_00202278, a0);
}

void Enemy_Despawn(Actor *a) {
    if (a != NULL) {
        if (!a->unk_5A0.f.b0 || !a->unk_5A0.f.b2) {
            return;
        }
        Enemy_SetVisible(a, 0, 1);
        Sfx_ReleaseOwned(a);
        a->unk_5A0.f.b2 = 0;
    }
}

void Enemy_Respawn(Actor *arg0) {
    MapObjArea *temp_17;
    MapObjArea **temp_2;
    ActorBody *temp_16;

    if (arg0 != NULL) {
        if (!(arg0->unk_5A0.b & 1)) {
            ((Actor *)arg0)->unk_5A1.f.b4 = 1;
            return;
        }
        ((Actor *)arg0)->unk_5A1.f.b4 = 0;
        ((Actor *)arg0)->unk_5A0.f.b2 = 1;
        temp_2 = arg0->area;
        if (temp_2 != NULL) {
            temp_17 = *temp_2;
            temp_16 = arg0->body;
            Map_DecodeTransform(
                    &temp_17->spawns[arg0->unk_4AC], temp_16, &temp_16->rot, &temp_16->scale);
            sceVu0AddVector(temp_16, temp_16, &temp_17->offset);
            sceVu0CopyVector(&temp_16->unk_10, temp_16);
            sceVu0CopyVector(&temp_16->unk_30, &temp_16->rot);
        }
        Enemy_InitBody(arg0);
        if (arg0->id != 0) {
            Enemy_InitState(arg0);
            Enemy_SetVisible(arg0, 1, 0);
        }
    }
}

void Enemy_InitBody(Actor *a0) {
    ActorBody *b;
    u32 i;
    ActorPartDef *e;
    ActorPart *ent;
    u16 *t;

    if (a0 != 0 && *(u16 *)a0 != 0) {
        t = (u16 *)a0->def;
        b = (ActorBody *)a0->body;
        b->hp = *t;
        b->unk_120.f.b0 = 0;
        b->unk_120.f.b1 = 0;
        memset(&b->area, 0, 0x60);
        memset(b->unk_144, 0, 0x28);
        for (i = 0; i < (u32)a0->part_count; i++) {
            e = ((ActorPartDef **)a0)[i + 0x12D];
            ent = &a0->parts[i];
            ent->value = e->value;
            ent->unk_160.f.b0 = 0;
            ent->unk_160.f.b2 = 0;
            memset(&ent->unk_0, 0, 0x20);
            memset(&ent->unk_20, 0, 0x20);
            memset(&ent->unk_20.m[2], 0, 0x20);
            memset(&ent->unk_60, 0, 0x20);
            if (!(e->unk_A0.w <= 0.0f)) {
                ent->unk_80.w = -100.0f;
                ent->unk_90.w = -100.0f;
            }
            Enemy_InitPartState(a0, i);
            Enemy_ResetPartAnim(a0, i);
        }
        memset(a0->pad_520, 0, 0x18);
        a0->unk_80 = 0;
        a0->unk_5A1.f.b5 = 0;
        Script_InitContext(a0->script, a0->data_handle, a0->unk_4A0, 8);
        Mdl_UpdateBoneMatrices((MdlInst *)(*b->inst), &matrix_from_data_001F2170, (s32)(0));
        Mdl_UpdateBoneMatrices((MdlInst *)(*b->inst), &matrix_from_data_001F2170, (s32)(1));
    }
}

void Enemy_SetPartModel(Actor *o, MapObjArea **b, u16 i) {
    MapSpawn *e = &(*b)->spawns[i];

    o->area = b;
    o->unk_4AC = i;
    o->unk_4AE = e->part_model;
}

void Enemy_SetVisible(Actor *arg0, s32 arg1, s32 arg2) {
    ActorBody *u;
    ActorDef *t;
    ActorPart *s;
    s32 i;

    u = arg0->body;
    t = arg0->def;
    if (arg0->parts != NULL) {
        for (i = 0; i < arg0->part_count; i++) {
            s = &arg0->parts[i];
            if (s != NULL && s->sfx != NULL) {
                if (s->unk_160.f.b2 && arg2 == 0) {
                    Sfx_SetFlag(s->sfx, 0);
                } else {
                    Sfx_SetFlag(s->sfx, arg1);
                }
            }
        }
    }
    if (u != NULL && t != NULL) {
        for (i = 0; i < 8; i++) {
            s = &arg0->parts[arg0->unk_9A[0][t->effects[i].part]];
            if (u->effects[i] != NULL) {
                if (s != NULL && s->unk_160.f.b2 && arg2 == 0) {
                    Sfx_SetFlag(u->effects[i], 0);
                } else {
                    Sfx_SetFlag(u->effects[i], arg1);
                }
            }
        }
    }
}

static inline FxInstance *load(Actor *o, u16 id, volatile s32 *flag) {
    FxInstance *r;

    r = NULL;
    if (id) {
        if (Sfx_IsLoaded(id)) {
            r = Sfx_Spawn(id, 1, 0, 0);
            *flag = 1;
        } else {
            r = Sfx_SpawnFromStam(id, (*o->model)->file, o->sfx_list, 1, 0, 0);
            *flag = 0;
        }
    }
    return r;
}

void Enemy_LoadSfx(Actor *o) {
    s32 i;
    ActorPart *e;
    volatile s32 flag;
    s32 id;
    ActorBody *q;
    u16 id1;

    Sfx_LoadStam((*o->model)->file, o->sfx_list, 8);
    for (i = 0; i < o->part_count; i++) {
        ActorPartDef *d = o->part_defs[i];

        e = &o->parts[i];
        if (d->sfxId) {
            e->sfx = load(o, d->sfxId, &flag);
            e->unk_160.f.b1 = flag;
        }
    }
    if (o->def->has_effects) {
        q = o->body;
        q->unk_120_mid = 0;
        for (i = 0; i < 8; i++) {
            id = o->def->effects[i].sfx_id;
            if (id) {
                FxInstance *r = NULL;

                if (id) {
                    if (Sfx_IsLoaded(id)) {
                        r = Sfx_Spawn(id, 1, 0, 0);
                        flag = 1;
                    } else {
                        r = Sfx_SpawnFromStam(id, (*o->model)->file, o->sfx_list, 1, 0, 0);
                        flag = 0;
                    }
                }
                q->effects[i] = r;
                q->unk_120_mid |= (u16)(flag << i);
            }
        }
    }
}

void Enemy_Spawn(Actor **pp) {
    Vec v0;
    Vec v1;
    u8 buf[0x100];
    Actor *a;
    ActorBody *b;
    MdlFrame *base;
    MdlRes **p4;
    s32 i;
    u8 *bs;
    ActorPartDef *e;
    ActorPart *ent;
    MdlInst *m;

    a = *pp;
    p4 = a->model;
    bs = (*p4)->file->addr;
    a->def = (ActorDef *)(bs + a->unk_10);
    a->motions = (ActorMotion *)(bs + a->unk_14);
    for (i = 0; i < a->part_count; i++) {
        a->part_defs[i] = (ActorPartDef *)(bs + a->unk_18[i]);
    }
    a->body = a->body_handle[0];
    a->parts = (ActorPart *)(a->body + 1);
    b = a->body;
    a->body->inst =
            (MdlInst **)Mdl_CreateInstance(enemy_list_sbss_00202280, p4, (s32)(-1), (s32)(-1));
    a->body->inst[0]->b2 = 0;
    a->body->inst[0]->b5 = 1;
    a->body->pos.y = -170.0f;
    b->hp = a->def->unk_0;
    a->unk_81 = 0;
    b->unk_B4 = 0xFF;
    b->unk_B5 = 0xFF;
    for (i = 0; i < a->part_count; i++) {
        e = ((ActorPartDef **)a)[i + 0x12D];
        ent = &a->parts[i];
        switch (e->unk_2C & 7) {
        case 1:
            b->unk_B4 = e->unk_2A;
            b->unk_B6 = i;
            break;
        case 2:
            b->unk_B5 = e->unk_2A;
            b->unk_B7 = i;
            break;
        }
        ent->value = e->value;
        ent->sfx = NULL;
        if (!(e->unk_A0.w <= 0.0f)) {
            a->unk_82[a->unk_81] = i;
            a->unk_81++;
            ent->unk_80.w = -100.0f;
            ent->unk_90.w = -100.0f;
        }
    }
    m = b->inst[0];
    base = (MdlFrame *)(sfx_all_sbss_00201F2C * (m->bone_count * 0x140 + 0x200) + (s32)m->data);
    Mdl_UpdateBoneMatricesCur(m, &matrix_from_data_001F2170);
    sceVu0CopyVector(&v0, &base->bones[b->unk_B5 + 1].m.m[3]);
    sceVu0CopyVector(&v1, &base->bones[b->unk_B4 + 1].m.m[3]);
    b->height = v0.y - v1.y;
    if (((Fn *)enemy_list_data_001F33A0)[a->id] != 0) {
        ((Fn *)enemy_list_data_001F33A0)[a->id](a, 0.0f);
    }
    if (a->body->scale.x == 0.0f) {
        sceVu0CopyVector(&a->body->scale, &matrix_from_data_001F2120);
    }
    if (a->area != 0) {
        MapObjArea *s = *a->area;
        ActorBody *t = a->body;

        Map_DecodeTransform(&s->spawns[a->unk_4AC], &t->pos, &t->rot, &t->scale);
        sceVu0AddVector(&t->pos, &t->pos, &s->offset);
        sceVu0CopyVector(&t->unk_10, &t->pos);
        sceVu0CopyVector(&t->unk_30, &t->rot);
    }
    a->unk_49C = 0;
    a->script = 0;
    if (a->id != 0) {
        EnemyScr_GetScriptPath(a->id, buf);
        a->script = Pool_Alloc(enemy_list_sbss_00202278, 0x1554);
        Script_InitContext(a->script, a->data_handle, a->unk_4A0, 8);
    }
    if (a->id != 0) {
        Enemy_UpdateModelMatrix(a);
    }
    Enemy_LoadSfx(a);
    a->unk_5A0.f.b1 = 0;
    a->unk_5A0.f.b0 = 1;
}

void EnemyData_Parse(Actor **a0, MdlRes **a1) {
    s32 dbc1;
    s32 dbc2;
    u8 *base;
    Actor *o;
    s32 n;
    s32 rcs;
    StamChunk *c;
    StamChunk *d;
    StamBlock *h;
    u32 i;
    u32 j;
    u32 cnt;
    s32 k;
    s32 m;
    ActorPartDef *e;
    s32 tbl[24];

    dbc2 = 0;
    dbc1 = 0;
    n = 0;
    rcs = 0;
    o = *a0;
    base = (*a1)->file->addr;
    switch (*(s32 *)base) {
    case 0x4D415453:
        c = (StamChunk *)(base + ((StamChunk *)base)->child_offset);
        cnt = ((StamChunk *)base)->child_count;
        for (i = 0; i < cnt; i++) {
            if (c->tag == ("STCI"[0] | ("STCI"[1] << 8) | ("STCI"[2] << 16) | ("STCI"[3] << 24))) {
                break;
            }
            c = (StamChunk *)((u8 *)c + c->size);
        }
        d = (StamChunk *)((u8 *)c + c->child_offset);
        for (i = 0; i < c->child_count; i++) {
            switch (d->tag) {
            case 0x61444243:
                h = &d->block;
                dbc1 = Stam_GetData(h) - base;
                h = (StamBlock *)((u8 *)h + h->next);
                dbc2 = Stam_GetData(h) - base;
                break;
            case 0x61545043:
                h = &d->block;
                tbl[n++] = Stam_GetData(h) - base;
                break;
            case 0x61524353:
                h = &d->block;
                rcs = Stam_GetData(h) - base;
                if (h->size == 0) {
                    rcs = 0;
                }
                break;
            }
            d = (StamChunk *)((u8 *)d + d->size);
        }
        break;
    }
    o->body_handle = (ActorBody **)Pool_Alloc(enemy_list_sbss_00202278, n * 0x170 + 0x640);
    o->model = a1;
    o->unk_10 = dbc1;
    o->unk_14 = dbc2;
    o->unk_4A0 = rcs;
    for (k = 0; k < 0x100; k++) {
        o->unk_9A[0][k] = 0xFF;
        o->unk_9A[1][k] = 0xFF;
        o->unk_9A[2][k] = 0xFF;
        o->unk_9A[3][k] = 0xFF;
    }
    for (k = 0; k < n; k++) {
        e = (ActorPartDef *)(base + tbl[k]);
        for (m = e->unk_2A; m < e->unk_2A + e->unk_2B; m++) {
            o->unk_9A[0][m] = k;
            if (e->unk_2D.f.b4) {
                o->unk_9A[1][m] = (u8)k;
            }
            if (e->unk_2D.f.b5) {
                o->unk_9A[2][m] = k;
            }
            if (e->value) {
                o->unk_9A[3][m] = k;
            }
        }
    }
    for (k = 0; k < n; k++) {
        o->unk_18[k] = tbl[k];
    }
    o->unk_78 = (*a1)->mesh_count;
    o->part_count = n;
}

void EnemyData_ParseWrap(Actor **arg0, MdlRes **arg1, u32 arg2, s8 arg3, void *arg4, void *arg5,
        s32 arg6, s32 arg7) {
    EnemyData_Parse(arg0, arg1);
}

u8 **EnemyData_LoadTextures(u8 **arg0_in) {
    s32 arg0 = (s32)arg0_in;
    MdlRes *res;
    MdlRes **h;
    MemPoolBlock *ttix;

    ttix = NULL;
    h = Tex_LoadArchive(enemy_list_sbss_00202280, (s32 *)arg0);
    if (h == NULL) {
        return NULL;
    }
    res = *h;
    if (res->b4 != 0) {
        ttix = res->file;
    }
    if (ttix != NULL) {
        Tex_RegisterTtix(ttix);
    }
    return (u8 **)h;
}

/* .data */
s32 enemy_list_data_001F33A0[0x100] = { (s32)Player_LoadModel, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

Vec enemy_list_data_001F37A0 = { 128.0f, 128.0f, 128.0f, 1.0f };
s32 enemy_mgr_update_sdata_00201DA8 = -1;
