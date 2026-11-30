#include "common.h"
#include "game/mdl.h"
typedef struct {
    u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:1; u8 b7:1;
    u8 c0:1; u8 c1:7;
    u8 pad[2];
} F;
typedef union { F f; u32 w; } FU;
typedef struct {
    u8 a0:1; u8 a1:1; u8 a2:1; u8 a3:1; u8 a4:1; u8 a5:1; u8 a6:1; u8 a7:1;
    u8 pad1;
    u8 c0:1; u8 c1:2; u8 c3:1; u8 c4:1; u8 c5:1; u8 c6:2;
    u8 pad3;
} Arg;
typedef struct {
    u16 x0:7; u16 x7:4; u16 x11:1; u16 x12:1; u16 x13:3;
    u8 pad[2];
} Arg2;
typedef union { Arg a; Arg2 b; } AU;
typedef struct { u16 x0; u8 pad[8]; u16 xA; u8 padC[3]; u8 xF; Vec v10; } Hd;
typedef Bits8 BF;
typedef struct { u16 x0; u8 p2[8]; u16 xA; u8 pC[3]; u8 xF; Vec x10; } Ent_Mdl_DrawMeshesC_1_0016D380;
typedef union {
    u32 w;
    struct { u16 a:7; u16 b:4; u16 c:1; u16 d:1; u16 e:3; u8 g0:1; u8 g1:2; u8 g3:5; u8 pad3; } f;
} P_Mdl_DrawMeshesC_1_0016D380;
typedef union {
    u32 w;
    struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:1; u8 b7:1; u8 pad[3]; } f;
} L;
typedef union { u32 w; struct { u16 a:7; u16 f:4; u16 g:1; u16 h:1; u16 r:3; u16 hi; } s; } U;
typedef union { u32 w; struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:1; u8 b7:1; } f; } FL;
typedef struct { u8 pad[0xA]; u16 hA; u8 pad2[3]; u8 xF; Vec v10; } Q;
extern BF D_00222A50[];
extern s32 gModelEmitSbss_00202008;
extern s32 gModelEmitSbss_00201F4C;
extern s32 gModelDrawSbss_00201F48;
void Mdl_DrawMeshesB_1_0016CD80(MdlRes *o, MdlInst *s1, MdlFrame *k2, Arg a);
void Mdl_DrawMeshesC_1_0016D380(MdlRes *o, MdlInst *b, s8 *c, s32 n, P_Mdl_DrawMeshesC_1_0016D380 p, s32 flag);
void Mdl_DrawMeshesD_1_0016D830(MdlRes *o, MdlInst *p, s8 *a2, s32 idx, U u);
void sceVu0CopyVector(Vec*, void *);
void sceVu0ApplyMatrix(Vec*, void *, Vec*);
s32 Gfx_SphereInFrustum_1_00153FA0(Vec *);
void Mdl_SetBlendMode_1_0016F280(P_Mdl_DrawMeshesC_1_0016D380);
void Mdl_EmitStrip_1_0016DED0(void *, void *, void *, P_Mdl_DrawMeshesC_1_0016D380);
void Mdl_BindTexture_0_0016F440(void *, void *, void *, s32, void *);
void Mdl_EmitPolys_1_0016EF70(Hd *, s8 *, s8 *, u32, s32, FU);
void Mdl_EmitMeshVu1B_1_0016EB70(Hd *, s8 *, s8 *, u32, MdlBone *, s32, s32, FU);
void Mdl_EmitMeshVu1_1_0016E760(void *, void *, void *, u32, void *, s32, s32, void *, void *, void *, FU);
void Mdl_EmitStripD_0_0016DC70(Q *, MdlInst *, s8 *, s32, U);

/* Mdl_DrawMeshesB_1_0016CD80 */

void Mdl_DrawMeshesB_1_0016CD80(MdlRes *o, MdlInst *s1, MdlFrame *k2, Arg a) {
    Vec V;
    Vec W;
    FU fl;
    AU b;
    FU g;
    s8 *base;
    MdlMesh *ents;
    s8 *hb;
    MdlBone *jt;
    s32 res;
    s8 *q;
    u32 hdr;
    u8 on;
    s8 *ji;
    s32 sz;
    u32 i;
    u8 k;
    s32 r;
    Hd *h;
    s8 *p;

    base = (s8 *)o->file->data;
    sz = o->file->x4 - (s32)base;
    hb = base + o->materials;
    ents = o->meshes;
    jt = k2->bones;
    res = 2;
    fl.w = 0;
    fl.f.b0 = 1;
    fl.f.b1 = 0;
    fl.f.b2 = 0;
    fl.f.b3 = 0;
    fl.f.b4 = 1;
    fl.f.b5 = 0;
    fl.f.b6 = D_00222A50[0].b4;
    fl.f.b7 = 0;
    fl.f.c0 = a.c5;
    if (s1->g6 == 0) {
        b.a = a;
        gModelEmitSbss_00202008 = gModelEmitSbss_00201F4C;
        if (!D_00222A50[0].b1 && !(b.b.x7 | b.b.x11 | b.b.x12) && o->b6) {
            gModelEmitSbss_00202008 = gModelDrawSbss_00201F48;
        }
        if (!s1->g1) return;
        if (o->motionCount == 0 && !s1->h0) {
            if (D_00222A50[0].b3) {
                res = 2;
            } else {
                sceVu0CopyVector(&V, o);
                V.w = 1.0f;
                sceVu0ApplyMatrix(&V, &jt->m, &V);
                V.w = o->v.w * jt->scale;
                res = Gfx_SphereInFrustum_1_00153FA0(&V);
            }
            if (res < 0) return;
        }
        if (a.c4) {
            a.c1 = 0;
            a.a6 = 1;
            fl.f.b7 = 1;
        }
        Mdl_SetBlendMode_1_0016F280(*(P_Mdl_DrawMeshesC_1_0016D380 *)&a);
        i = 0;
        if (i < o->meshCount) {
            on = a.c3;
            do {
                if (i == 0 && on) continue;
                r = res;
                k = i;
                p = base + ents[k].geom;
                q = base + ents[k].material;
                ji = (s8 *)k2 + (k + 1) * 0x140;
                hdr = *(u16 *)p;
                h = (Hd *)p;
                if (((MdlBone *)(ji + 0xC0))->f3) continue;
                if (((MdlBone *)(ji + 0xC0))->f5) continue;
                p += 0x10;
                if (h->xF & 1) {
                    if (r == 2) {
                        if (D_00222A50[0].b3) {
                            r = 2;
                        } else {
                            sceVu0CopyVector(&W, &h->v10);
                            W.w = 1.0f;
                            sceVu0ApplyMatrix(&W, &((MdlBone *)(ji + 0xC0))->m, &W);
                            W.w = h->v10.w * (&k2->bones[k] + 1)->scale;
                            r = Gfx_SphereInFrustum_1_00153FA0(&W);
                        }
                        if (r < 0) continue;
                    }
                    p += 0x10;
                }
                Mdl_EmitStrip_1_0016DED0(h, s1, k2, *(P_Mdl_DrawMeshesC_1_0016D380 *)&a);
                if (h->xA != 0xFFFF || !s1->g3) {
                    Mdl_BindTexture_0_0016F440(o, s1, hb + (u16)h->xA * 64, sz, &fl.f);
                    g = fl;
                    if (r < 2 && !g.f.b5) {
                        Mdl_EmitPolys_1_0016EF70(h, p, q, hdr, sz, g);
                    } else {
                        Mdl_EmitMeshVu1B_1_0016EB70(h, p, q, hdr, &jt[k] + 1, r, sz, g);
                    }
                } else {
                    Mdl_EmitMeshVu1_1_0016E760(h, p, q, hdr, (&jt[k] + 1), r, sz, hb, o, s1, fl);
                }
            } while (++i < o->meshCount);
        }
    }
}

/* Mdl_DrawMeshesC_1_0016D380 */

static inline s32 chk(P_Mdl_DrawMeshesC_1_0016D380 q) { return q.f.b | q.f.c | q.f.d; }

void Mdl_DrawMeshesC_1_0016D380(MdlRes *o, MdlInst *b, s8 *c, s32 n, P_Mdl_DrawMeshesC_1_0016D380 p, s32 flag) {
    s8 *base;
    MdlMesh *e;
    MdlMesh *ep;
    s8 *tbl;
    s8 *cc;
    s8 *fp;
    u32 d0;
    u8 idx;
    s32 len;
    s8 *ce;
    s32 r;
    s8 *s0;
    Ent_Mdl_DrawMeshesC_1_0016D380 *h;
    s32 k;
    L l;
    P_Mdl_DrawMeshesC_1_0016D380 sv;
    P_Mdl_DrawMeshesC_1_0016D380 q;
    L l2;
    Vec v;

    base = (s8 *)o->basep[0];
    ep = o->meshes;
    tbl = base + o->materials;
    len = o->basep[1] - (s32)base;
    cc = c + 0xC0;
    r = 2;
    l.w = 0; l.f.b0 = 1; l.f.b1 = 0; l.f.b2 = 0; l.f.b3 = 0; l.f.b4 = 1; l.f.b5 = 0; l.f.b6 = ((Flags8 *)D_00222A50)[0].f.b4; idx = flag; l.f.b7 = idx;
    if (b->x24hi) return;
    q = p;
    gModelEmitSbss_00202008 = gModelEmitSbss_00201F4C;
    if (!((Flags8 *)D_00222A50)[0].f.b1 && !(q.f.b | q.f.c | q.f.d) && o->b6) {
        gModelEmitSbss_00202008 = gModelDrawSbss_00201F48;
    }
    if (!b->x24.f.b1) return;
    if (flag) {
        sv = p;
        p.f.g1 = 0;
        Mdl_SetBlendMode_1_0016F280(p);
        p = sv;
    } else {
        Mdl_SetBlendMode_1_0016F280(p);
    }
    idx = n;
    e = ep + idx;
    ce = c + (idx + 1) * 0x140;
    s0 = base + e->geom;
    fp = base + e->material;
    d0 = *(u16 *)s0;
    h = (Ent_Mdl_DrawMeshesC_1_0016D380 *)s0;
    if (((Flags8 *)(ce + 0x1F8))->f.b3) return;
    if (((Flags8 *)(ce + 0x1F8))->f.b5) return;
    s0 += 0x10;
    if (h->xF & 1) {
        if (((Flags8 *)D_00222A50)[0].f.b3) {
            r = 2;
        } else {
            sceVu0CopyVector(&v, &h->x10);
            v.w = 1.0f;
            sceVu0ApplyMatrix(&v, ce + 0xC0, &v);
            v.w = h->x10.w * *(f32 *)((u8 *)(idx * 0x140) + (s32)c + 0x334);
            r = Gfx_SphereInFrustum_1_00153FA0(&v);
        }
        if (r < 0) return;
        s0 += 0x10;
    }
    Mdl_EmitStrip_1_0016DED0(h, b, c, p);
    k = h->xA;
    if (k != 0xFFFF || !b->x24.f.b3) {
        Mdl_BindTexture_0_0016F440(o, b, tbl + (u16)k * 64, len, &l);
        l2 = l;
        if (r < 2 && !l2.f.b5) {
            Mdl_EmitPolys_1_0016EF70((void *)h, s0, fp, d0, len, *(FU *)&l2);
        } else {
            Mdl_EmitMeshVu1B_1_0016EB70((void *)h, s0, fp, d0, (MdlBone *)(cc + idx * 0x140 + 0x140), r, len, *(FU *)&l2);
        }
    } else {
        Mdl_EmitMeshVu1_1_0016E760(h, s0, fp, d0, (cc + idx * 0x140 + 0x140), r, len, tbl, o, b, *(FU *)&l);
    }
}

/* Mdl_DrawMeshesD_1_0016D830 */

void Mdl_DrawMeshesD_1_0016D830(MdlRes *o, MdlInst *p, s8 *a2, s32 idx, U u) {
    s32 size;
    s32 x0;
    MdlBone *m;
    s32 j;
    u16 hv;
    s32 off;
    MdlMesh *tbl;
    s32 k;
    Q *e;
    s8 *q;
    s32 r;
    MdlFile *h;
    s32 base;
    s32 w;
    Vec v;
    FL fl;
    U u2;
    FL fl2;

    tbl = o->meshes;
    h = o->file;
    m = (MdlBone *)(a2 + 0xC0);
    x0 = h->data;
    size = h->x4 - x0;
    base = x0 + o->materials;
    fl.w = 0;
    fl.f.b0 = 1;
    fl.f.b1 = 0;
    fl.f.b2 = 0;
    fl.f.b3 = 0;
    fl.f.b4 = 1;
    fl.f.b5 = 0;
    fl.f.b6 = ((Flags8 *)D_00222A50)[0].f.b4;
    fl.f.b7 = 0;
    k = 2;
    if (p->x24hi != 0) return;
    u2 = u;
    gModelEmitSbss_00202008 = gModelEmitSbss_00201F4C;
    if (!((Flags8 *)D_00222A50)[0].f.b1) {
        if ((u2.s.f | u2.s.g | u2.s.h) == 0 && o->b6) gModelEmitSbss_00202008 = gModelDrawSbss_00201F48;
    }
    if (!p->x24.f.b1) return;
    j = m[idx].index;
    q = (s8 *)(x0 + tbl[j].geom);
    e = (Q *)q;
    r = x0 + tbl[j].material;
    w = *(u16 *)e;
    if (j == 0xFF) return;
    if (((Flags8 *)(a2 + idx * 0x140 + 0x1F8))->f.b3) return;
    if (((Flags8 *)(a2 + idx * 0x140 + 0x1F8))->f.b5) return;
    Mdl_SetBlendMode_1_0016F280(*(P_Mdl_DrawMeshesC_1_0016D380 *)&u);
    q += 0x10;
    if (e->xF & 1) {
        if (((Flags8 *)D_00222A50)[0].f.b3) {
            k = 2;
        } else {
            sceVu0CopyVector(&v, &e->v10);
            v.w = 1.0f;
            sceVu0ApplyMatrix(&v, (s8 *)&m[idx], &v);
            v.w = e->v10.w * m[idx].scale;
            k = Gfx_SphereInFrustum_1_00153FA0(&v);
        }
        if (k < 0) return;
        q += 0x10;
    }
    Mdl_EmitStripD_0_0016DC70(e, p, a2, idx, u);
    if ((hv = e->hA) != 0xFFFF || !p->x24.f.b3) {
        Mdl_BindTexture_0_0016F440(o, p, (void *)(base + hv * 64), size, &fl);
        fl2 = fl;
        if (k < 2 && !fl2.f.b5) {
            Mdl_EmitPolys_1_0016EF70((void *)e, q, (s8 *)r, w, size, *(FU *)&fl2);
        } else {
            Mdl_EmitMeshVu1B_1_0016EB70((void *)e, q, (s8 *)r, w, (MdlBone *)&m[idx], k, size, *(FU *)&fl2);
        }
    } else {
        Mdl_EmitMeshVu1_1_0016E760(e, q, (void *)r, w, &m[idx], k, size, (void *)base, o, p, *(FU *)&fl);
    }
}
