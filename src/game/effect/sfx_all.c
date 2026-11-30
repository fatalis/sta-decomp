#include "m2c.h"
#include "actor.h"
#include "common.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/core.h"
#include "game/fx.h"
typedef struct { u8 t:3; u8 r:5; u8 pad[3]; u8 c0:4; u8 c4:1; u8 c5:3; } S_Sfx_DrawAll_1_00168A40;
typedef struct { u16 prev; u16 next; u16 x4; } L;
typedef struct { u8 a:2; u8 b:1; u8 c:5; } BF;
typedef struct {
    u8 pad0[0x2D];
    Flags8 f2D;
} X;
typedef struct {
    u8 pad0[0xC];
    s8 *fC;
    u8 pad10[0x1D];
    Flags8 f2D;
    u8 pad2E[0x32];
} E_Sfx_UpdateInstance_0_00168D70;
typedef struct {
    u16 prev;
    u16 next;
    u16 f4;
} Node_Sfx_UpdateInstance_0_00168D70;
typedef struct { u8 pad[0xBA]; u16 xBA; } T;
typedef struct { u8 pad[0x158]; T *p158; } S_Sfx_UpdateTransforms_1_00169030;
typedef struct { u8 pad[0x2D]; Flags8 f2D; Flags8 f2E; u8 pad2[0x30 - 0x2F]; } M3_Sfx_UpdateAll_1_00169400;
typedef struct { M3_Sfx_UpdateAll_1_00169400 m[2]; } E_Sfx_UpdateAll_1_00169400;
typedef struct { f32 v[12]; } M3_Sfx_CullFinished_0_00169630;
typedef struct Node_Sfx_SpawnFromStam_2_00169BD0 { s32 id; s32 size; u32 lo:8; u32 off:24; u16 pad; u16 count; s32 x10, x14, x18; } Node_Sfx_SpawnFromStam_2_00169BD0;
typedef ResNode Node_Sfx_LoadStam_1_00169D70;
typedef struct { u8 pad[0x22]; s16 x22; } Obj_Sfx_LoadStam_1_00169D70;
typedef struct { Obj_Sfx_LoadStam_1_00169D70 *obj; } Blk;
extern FxParticle *gSfxSystemSbss_00201FC0;
extern L *gSfxSystemSbss_00201FD4;
extern BF D_00222A50[];
extern FxInstance gSfxSystemBss_003407E0[];
extern E_Sfx_UpdateInstance_0_00168D70 *gSfxAllSbss_00201FD0;
extern u8 gSfxAllBss_0042D7E0[];
extern s8 gMatrixFromData_001F2160[];
extern s8 gMatrixFromData_001F2170[];
extern S_Sfx_UpdateTransforms_1_00169030 **gPlayerSbss_002022BC;
extern s32 gSfxSystemBss_0042D850[];
extern s32 *gSfxSystemSbss_00201FE8;
extern s32 gSfxSystemBss_003406E0[];
extern u8 gSfxAllSbss_00201FE0;
extern s32 gSfxAllSbss_00201FE4;
extern s32 gSfxAllSdata_00201C98;
extern s32 gSfxAllSbss_00201FB0;
extern s32 gSfxAllSdata_00201CB8;
s32 Sfx_UpdateInstance_0_00168D70(u16 id, FxParticle *o, X *x);
s32 Sfx_UpdateTransforms_1_00169030(f32 f);
s32 Sfx_UpdateNode_1_001697A0(FxInstance *o, f32 dt);
void Sfx_ResetTree_0_001698E0(FxInstance *t, FxNode *n);
s32 Sfx_Spawn_2_00169B50(s32 id, s32 a1, s32 a2, s32 a3);
s32 Sfx_SpawnFromStam_2_00169BD0(s32 id, s32 *a1, s32 a2, s32 a3, s32 a4, s32 a5);
void Sfx_RegisterList_0_00169D00(s32 *p, u32 n);
s32 Sfx_LoadStam_1_00169D70(s32 *a0, Blk **a1, u32 n);
void Sfx_DrawBillboard_0_00168480(FxInstance *, FxNode *, FxEmitter *, S_Sfx_DrawAll_1_00168A40 *);
void Sfx_DrawMesh_0_00167C90(FxInstance *, FxNode *, FxEmitter *, S_Sfx_DrawAll_1_00168A40 *);
void Sfx_SortByDepth_0_001679E0(u16);
void FxTable_CallA_0_0014D8E0(u16, FxParticle *);
void Fx_GetWorldMatrix_1_00163C80(FxParticle *, f32 *);
void sceVu0CopyVector(void *, void*);
void SndCh_SetPositionStatic_1_00131330(s32, f32 *);
void Mdl_DestroyInstance_0_001745D0(void *, s8 *);
void sceVu0CopyMatrix(Mtx *, void *);
void Camera_Update_1_001C8F90(Mtx *);
void sceVu0InversMatrix(Mtx *, Mtx *);
void sceVu0MulMatrix(void *, Mtx *, Mtx *);
void Sfx_Free_1_001670E0(FxInstance *);
void Fx_UpdateChildren_1_00162700(FxInstance *, f32, s8);
s32 Sfx_Create_2_00169F40(s32 *, s32, s32, s32, s32, s32, u16);
Node_Sfx_SpawnFromStam_2_00169BD0* Node_FindById_2_0014DCD0(Node_Sfx_SpawnFromStam_2_00169BD0 *, s32);
void sprintf(s8 *, const s8 *, s32);
void Mdl_Free_0_00170250(void *a, s32 b);
Blk* Mdl_LoadChunk_0_00170000(u8 *, s32 *, Node_Sfx_LoadStam_1_00169D70 *);

/* Sfx_DrawAll_1_00168A40 */
void Sfx_DrawAll_1_00168A40(void) {
    s32 i;
    s32 j;
    s32 saved;
    FxInstance *e;
    u16 idx;

    if (gSfxAllSbss_00201FE0 == 1) {
        saved = gSfxAllSbss_00201F2C;
        gSfxAllSbss_00201F2C = gSfxAllSbss_00201FE4;
    } else if (gSfxAllSbss_00201FE0 == 2) {
        if (gSfxAllSbss_00201F2C == !(gSfxAllSbss_00201FE4 != 0)) return;
    }
    D_00222A50[0].b = 1;
    Sfx_SortByDepth_0_001679E0(gSfxAllSdata_00201CA4);
    for (idx = gSfxAllSdata_00201CA4; idx != 0xFFFF; idx = gSfxSystemSbss_00201FD4[idx].next) {
        volatile FxParticle *b = &gSfxSystemSbss_00201FC0[idx];
        FxEmitter *m = b->inst->emitters[b->node];
        S_Sfx_DrawAll_1_00168A40 *s = (S_Sfx_DrawAll_1_00168A40 *)&m->x10;
        FxInstance *be = b->inst;
        if (be->h1 && be->b16) {
            switch (s->t) {
            case 0:
            case 1:
                Sfx_DrawBillboard_0_00168480(be, &be->nodes[b->node], m, s);
                break;
            case 2:
                Sfx_DrawMesh_0_00167C90(be, &be->nodes[b->node], m, s);
                break;
            }
        }
    }
    for (i = 0, e = gSfxSystemBss_003407E0; i < 0x100; i++, e++) {
        if (e->h0 && !e->h4) {
            GsPkt_CloseChain_1_001549D0();
            if (e->header->b3) {
                GsPkt_SetLayer_1_00154700(5, 0);
            } else {
                GsPkt_SetLayerB_0_00154610(5, 0);
            }
            for (j = 1; j < e->nodeCount; j++) {
                FxNode *sub = &e->nodes[j];
                FxEmitter *m = e->emitters[j];
                S_Sfx_DrawAll_1_00168A40 *s = (S_Sfx_DrawAll_1_00168A40 *)&m->x10;
                if (e->h1 && e->b16 && !s->c4) {
                    switch (s->t) {
                    case 0:
                    case 1:
                        Sfx_DrawBillboard_0_00168480(e, sub, m, s);
                        break;
                    case 2:
                        Sfx_DrawMesh_0_00167C90(e, sub, m, s);
                        break;
                    }
                }
            }
            GsPkt_EndLayer_1_00155900();
        }
    }
    D_00222A50[0].b = 0;
    if (gSfxAllSbss_00201FE0 == 1) gSfxAllSbss_00201F2C = saved;
}

/* Sfx_UpdateInstance_0_00168D70 */

s32 Sfx_UpdateInstance_0_00168D70(u16 id, FxParticle *o, X *x) {
    f32 v[4];
    f32 m[16];
    FxEmitter *d;
    FxNode *ch;
    E_Sfx_UpdateInstance_0_00168D70 *e;

    d = o->inst->emitters[o->node];
    x->f2D.f.b3 = 0;
    if ((d->x10 & 7) == 2) {
        gSfxAllSbss_00201FD0[id].f2D.f.b2 = 0;
        gFxSpawnSbss_00201FDC--;
    }
    if (o->dead) {
        o->active = 0;
        o->b1 = 0;
        o->dead = 0;
        ch = &o->inst->nodes[o->node];
        ch->count--;
        if (id == ch->head) {
            ch->head = (*(Node_Sfx_UpdateInstance_0_00168D70 **)&gSfxSystemSbss_00201FD4)[ch->head].f4;
        }
        Sfx_ListInsert_0_0016AF40(ch->head, id, d->x14b4);
        return 0;
    }
    FxTable_CallA_0_0014D8E0(d->proc, o);
    if (o->sound != -1) {
        if (o->local) {
            Fx_GetWorldMatrix_1_00163C80(o, m);
            sceVu0CopyVector(v, &m[12]);
        } else {
            sceVu0CopyVector(v, o);
        }
        SndCh_SetPositionStatic_1_00131330(o->sound, v);
        SndCh_Stop_2_00131440(o->sound);
    }
    Attack_TriggerSfxEvent_0_001D21E0(o, 1);
    o->dead = 1;
    o->life = (u32)(o->b1 = 0);
    if ((d->x10 & 7) == 2) {
        e = &gSfxAllSbss_00201FD0[id];
        if (e->fC) {
            Mdl_DestroyInstance_0_001745D0(gSfxAllBss_0042D7E0, e->fC);
            e->fC = 0;
        }
    }
    return 1;
}

/* Sfx_UpdateTransforms_1_00169030 */
static inline f32 u2f_Sfx_UpdateTransforms_1_00169030(u32 x) { return x; }
static inline s32 busy(FxInstance *e) {
    u32 n; u32 j; s32 found = 0;
    n = e->nodeCount; for (j = 1; j < n; j++) { if (0 < e->nodes[j].count) { found = 1; break; } }
    return found;
}
static inline void reloc(FxInstance *e) {
    if (e != NULL) {
        s32 n; s8 *base; s32 j;
        n = e->nodeCount; base = *e->xE70 + e->xE7C;
        for (j = 0; j < n; j++) {
            e->emitters[j] = (FxEmitter *)(base + e->nodes[j].off);
        }
    }
}

s32 Sfx_UpdateTransforms_1_00169030(f32 f) {
    s32 i;
    s32 n;
    FxInstance *e;
    s32 v;
    f32 d;
    f32 r;
    Mtx m1;
    Mtx m2;

    n = 0;
    for (i = 0, e = gSfxSystemBss_003407E0; i < 0x100; i++, e++) {
        if (!e->h0) continue;
        n++;
        if (e->h5) {
            e->b16 = 1;
        } else {
            if (gSfxAllSdata_00201C98 == 0) {
                v = 1;
            } else {
                d = Vec_Distance_3_00146940(&e->m.m[3], (gPlayerSbss_002022E4 != NULL && gPlayerSbss_002022E4->unk518 != NULL) ? &gPlayerSbss_002022E4->body->ctl.pos : gMatrixFromData_001F2160);
                if (gPlayerSbss_002022BC != NULL && (*gPlayerSbss_002022BC)->p158 != NULL) {
                    r = u2f_Sfx_UpdateTransforms_1_00169030((*gPlayerSbss_002022BC)->p158->xBA);
                } else {
                    r = 0.0f;
                }
                v = d < r;
            }
            e->b16 = v;
        }
        if (e->h5) {
            sceVu0CopyMatrix(&m1, gMatrixFromData_001F2170);
            m1.m[3].x = e->emitters[0]->x4C.v[0];
            m1.m[3].y = e->emitters[0]->x4C.v[1];
            m1.m[3].z = e->emitters[0]->x4C.v[2];
            *(s32 *)&m1.m[3].w = 0;
            m1.m[3].w = 1.0f;
            Camera_Update_1_001C8F90(&m2);
            sceVu0InversMatrix(&m2, &m2);
            sceVu0MulMatrix(e, &m2, &m1);
        }
        if (e->h3) {
            if (!busy(e)) {
                Sfx_Free_1_001670E0(e);
            }
        } else {
            reloc(e);
            if (Sfx_UpdateNode_1_001697A0(e, f)) {
                e->h3 = 1;
            }
            sceVu0CopyVector(&e->xEC0, &e->m.m[3]);
        }
    }
    return n;
}

/* Sfx_UpdateAll_1_00169400 */

void Sfx_UpdateAll_1_00169400(f32 dt) {

    u16 i;
    u16 idx;
    u16 next;
    FxParticle *o;
    M3_Sfx_UpdateAll_1_00169400 *e;
    s32 r;

    if (gSfxAllSbss_00201FE0 == 1) return;
    gSfxAllSbss_00201FB0 = Sfx_UpdateTransforms_1_00169030(dt);
    {
    u16 h[2] = {0};
    h[0] = gSfxAllSdata_00201C9C;
    h[1] = gSfxAllSdata_00201CA4;
    for (i = 0; i < 2; i++) {
        idx = h[i];
        while (idx != 0xFFFF) {
            o = &gSfxSystemSbss_00201FC0[idx];
            next = gSfxSystemSbss_00201FD4[idx].next;
            if (o->active) {
                e = &((E_Sfx_UpdateAll_1_00169400 *)gSfxAllSbss_00201FD0)[idx].m[gSfxAllSbss_00201F2C];
                if (o->inst->b4 || o->dead) {
                    r = 1;
                    e->f2D.f.b3 = 0;
                } else {
                    if (e->f2E.f.b1) {
                        e->f2D.f.b3 = 1;
                        e->f2E.f.b1 = 0;
                    }
                    r = Fx_UpdateEmitter_0_00160370(o, e, dt);
                }
                if (r) Sfx_UpdateInstance_0_00168D70(idx, o, e);
            }
            idx = next;
        }
    }
    }
    GlowFx_Update_0_001E0C10(dt);
    if (gSfxAllSbss_00201FE0 == 2 && gSfxAllSbss_00201FE4 == gSfxAllSbss_00201F2C) gSfxAllSbss_00201FE0 = 1;
}

/* Sfx_CullFinished_0_00169630 */

void Sfx_CullFinished_0_00169630(void) {
    u16 h[2] = {0};
    s32 i; s32 idx; s32 next;

    h[0] = gSfxAllSdata_00201C9C;
    h[1] = gSfxAllSdata_00201CA4;
    for (i = 0; i < 2; i++) {
        idx = h[i];
        while (idx != 0xFFFF) {
            next = gSfxSystemSbss_00201FD4[idx].next;
            if (((FxParticle *)gSfxSystemSbss_00201FC0)[idx].active) { *(M3_Sfx_CullFinished_0_00169630 *)((s32)&gSfxAllSbss_00201FD0[idx] + gSfxAllSbss_00201F2C * 0x30) = *(M3_Sfx_CullFinished_0_00169630 *)((s32)&gSfxAllSbss_00201FD0[idx] + !(gSfxAllSbss_00201F2C != 0) * 0x30); }
            idx = next;
        }
    }
}

/* Sfx_CompactPool_3_00169780 */
void Sfx_CompactPool_3_00169780(void) {
    Pool_Compact_2_00128210(gSfxSystemBss_0042D850);
}

/* Sfx_PlanCompactPool_3_00169790 */
void Sfx_PlanCompactPool_3_00169790(void) {
    Pool_PlanCompact_1_00128460(gSfxSystemBss_0042D850, -1U);
}

/* Sfx_UpdateNode_1_001697A0 */
static inline f32 u2f_Sfx_UpdateNode_1_001697A0(u32 x) { return x; }

s32 Sfx_UpdateNode_1_001697A0(FxInstance *o, f32 dt) {
    FxHeader *p;
    f32 lim;

    p = o->header;
    lim = 0.033333335f * u2f_Sfx_UpdateNode_1_001697A0(p->period);
    if (p == NULL) return 0;
    if (o->stop) return 0;
    if (lim < o->time + dt) {
        if (!(p->flags & 1)) {
            o->time = lim;
            return 1;
        }
        o->time = 0.0f;
        Sfx_ResetTree_0_001698E0(o, o->nodes);
    }
    if (o->b2 && o->b16 && o->nodes[0].child != 0) {
        Fx_UpdateChildren_1_00162700(o, dt, o->nodes[0].child);
    }
    if (o->b2) {
        o->time += dt;
    }
    return 0;
}

/* Sfx_ResetTree_0_001698E0 */
static inline void g2(FxInstance *t, FxNode *n) {
    n->emitted = 0.0f;
    if (n->child) {
        Sfx_ResetTree_0_001698E0(t, &t->nodes[n->child]);
    }
    if (n->next) {
        Sfx_ResetTree_0_001698E0(t, &t->nodes[n->next]);
    }
}
static inline void g1(FxInstance *t, FxNode *n) {
    n->emitted = 0.0f;
    if (n->child) {
        g2(t, &t->nodes[n->child]);
    }
    if (n->next) {
        g2(t, &t->nodes[n->next]);
    }
}

void Sfx_ResetTree_0_001698E0(FxInstance *t, FxNode *n) {
    n->emitted = 0.0f;
    if (n->child) {
        g1(t, &t->nodes[n->child]);
    }
    if (n->next) {
        g1(t, &t->nodes[n->next]);
    }
}

/* Sfx_Spawn_2_00169B50 */
s32 Sfx_Spawn_2_00169B50(s32 id, s32 a1, s32 a2, s32 a3) {
    if (id == 0) return 0;
    return Sfx_Create_2_00169F40(gSfxSystemSbss_00201FE8, gSfxAllBss_0033F6D0[id], (s32)gSfxSystemBss_003406E0, a1, a2, a3, id);
}

/* Sfx_IsLoaded_2_00169BB0 */
s32 Sfx_IsLoaded_2_00169BB0(s32 i)
{
    return gSfxAllBss_0033F6D0[i] != 0;
}

/* Sfx_SpawnFromStam_2_00169BD0 */
s32 Sfx_SpawnFromStam_2_00169BD0(s32 id, s32 *a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    Node_Sfx_SpawnFromStam_2_00169BD0 *h;
    Node_Sfx_SpawnFromStam_2_00169BD0 *p;
    u32 i;
    s8 buf[256];
    h = Node_FindById_2_0014DCD0((Node_Sfx_SpawnFromStam_2_00169BD0 *)*a1, gSfxAllSdata_00201CA8);
    if (id == 0) return 0;
    if (h == NULL) return 0;
    p = (Node_Sfx_SpawnFromStam_2_00169BD0 *)((s8 *)h + h->off);
    for (i = 0; i < h->count; i++) {
        if (p->id == gSfxCreateSdata_00201CAC && p->x18 == id) {
            return Sfx_Create_2_00169F40(a1, (s32)p - *a1, a2, a3, a4, a5, id);
        }
        p = (Node_Sfx_SpawnFromStam_2_00169BD0 *)((s8 *)p + p->size);
    }
    sprintf(buf, "SFX(%d) not found from STAM", id);
    return 0;
}

/* Sfx_RegisterList_0_00169D00 */

void Sfx_RegisterList_0_00169D00(s32 *p, u32 n)
{
    u32 i;
    for (i = 0; i < n; i++) {
        if (p[i]) {
            Mdl_Free_0_00170250(gSfxAllBss_0042D7E0, p[i]);
            p[i] = 0;
        }
    }
}

/* Sfx_LoadStam_1_00169D70 */

s32 Sfx_LoadStam_1_00169D70(s32 *a0, Blk **a1, u32 n) {
    Node_Sfx_LoadStam_1_00169D70 *h;
    s32 cnt;
    Node_Sfx_LoadStam_1_00169D70 *p;
    u32 i;
    Blk *b;
    h = Node_FindById_2_0014DCD0((Node_Sfx_LoadStam_1_00169D70 *)*a0, gSfxAllSdata_00201CB8);
    for (i = 0; i < n; i++) {
        a1[i] = 0;
    }
    if (h == NULL) return 0;
    cnt = 0;
    p = (Node_Sfx_LoadStam_1_00169D70 *)((s8 *)h + h->off);
    for (i = 0; i < h->count; i++) {
        if (p->id == ("STAM"[0] | (("STAM")[1] << 8) | (("STAM")[2] << 16) | (("STAM")[3] << 24))) {
            b = Mdl_LoadChunk_0_00170000(gSfxAllBss_0042D7E0, a0, p);
            b->obj->x22++;
            *a1++ = b;
            cnt++;
        }
        p = (Node_Sfx_LoadStam_1_00169D70 *)((s8 *)p + p->size);
    }
    return cnt;
}

/* .rodata */

/* .bss */
u8 gSfxAllBss_0042D7E0[0x70];
