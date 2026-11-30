/* Draws every mesh of a model: the loop form of Mdl_DrawMeshesB_1_0016CD80 (model_draw.c),
 * same types; the second mesh is drawn with blend bit a6 set, the others with the
 * caller's flags (sv). */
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
extern Bits8 D_00222A50[];
extern s32 gModelEmitSbss_00202008;
extern s32 gModelEmitSbss_00201F4C;
extern s32 gModelDrawSbss_00201F48;
void sceVu0CopyVector(Vec*, void *);
void sceVu0ApplyMatrix(Vec *, Mtx *, Vec *);
s32 Gfx_SphereInFrustum_1_00153FA0(Vec *);
void Mdl_SetBlendMode_1_0016F280(Arg);
void Mdl_EmitStrip_1_0016DED0(Hd *, MdlInst *, MdlFrame *, Arg);
void Mdl_BindTexture_0_0016F440(MdlRes *, MdlInst *, s8 *, s32, F *);
void Mdl_EmitPolys_1_0016EF70(Hd *, s8 *, s8 *, u32, s32, FU);
void Mdl_EmitMeshVu1B_1_0016EB70(Hd *, s8 *, s8 *, u32, MdlBone *, s32, s32, FU);
void Mdl_EmitMeshVu1_1_0016E760(Hd *, s8 *, s8 *, u32, MdlBone *, s32, s32, s8 *, MdlRes *, MdlInst *, FU);

void Mdl_DrawMeshes_1_0016C7E0(MdlRes *o, MdlInst *s1, MdlFrame *k2, Arg a) {
    Vec V;
    Vec W;
    FU fl;
    Arg sv;
    AU b;
    FU g;
    s8 *base;
    MdlMesh *ents;
    s8 *hb;
    MdlBone *jt;
    s32 res;
    s8 *q;
    u32 hdr;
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
    sv = a;
    fl.w = 0;
    fl.f.b0 = 1;
    fl.f.b1 = 0;
    fl.f.b2 = 0;
    fl.f.b3 = 0;
    fl.f.b4 = 1;
    fl.f.b5 = 0;
    fl.f.b6 = 0;
    fl.f.b7 = 0;
    fl.f.c0 = a.c5;
    if (s1->g6) return;
    b.a = a;
    gModelEmitSbss_00202008 = gModelEmitSbss_00201F4C;
    if (!D_00222A50[0].b1 && !(b.b.x7 | b.b.x11 | b.b.x12) && o->b6) {
        gModelEmitSbss_00202008 = gModelDrawSbss_00201F48;
    }
    if (!s1->g1) return;
    if (o->motionCount == 0) {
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
    i = 0;
    if (i < o->meshCount) {
        do {
            if (i == 1) {
                a.a6 = 1;
                Mdl_SetBlendMode_1_0016F280(a);
            } else {
                a = sv;
                Mdl_SetBlendMode_1_0016F280(sv);
            }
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
            Mdl_EmitStrip_1_0016DED0(h, s1, k2, a);
            if (h->xA != 0xFFFF || !s1->g3) {
                Mdl_BindTexture_0_0016F440(o, s1, hb + (u16)h->xA * 64, sz, &fl.f);
                g = fl;
                if (r < 2 && !g.f.b5) {
                    Mdl_EmitPolys_1_0016EF70(h, p, q, hdr, sz, g);
                } else {
                    Mdl_EmitMeshVu1B_1_0016EB70(h, p, q, hdr, &jt[k] + 1, r, sz, g);
                }
            } else {
                Mdl_EmitMeshVu1_1_0016E760(h, p, q, hdr, &jt[k] + 1, r, sz, hb, o, s1, fl);
            }
        } while (++i < o->meshCount);
    }
}
