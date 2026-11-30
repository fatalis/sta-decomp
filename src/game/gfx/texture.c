#include "m2c.h"
#include "common.h"
#include "include_asm.h"
#include "game/gfx.h"
#include "game/texture.h"
typedef struct {
    u64 SBP:14; u64 p0:2; u64 SBW:6; u64 p1:2; u64 SPSM:6; u64 p2:2;
    u64 DBP:14; u64 p3:2; u64 DBW:6; u64 p4:2; u64 DPSM:6; u64 p5:2;
} Bbuf;
typedef struct { s32 x0; s32 x4; } Img;
typedef struct { u8 pad0[8]; s32 off[7]; s32 x24; Bbuf bb; Bbuf pb; u8 pad38[8]; } M;
typedef struct { u8 pad0[0x10]; M m; } Ent;
typedef struct {
    GsTexture0 t0;
    GsTexture1 t1;
    Img *x10;
    u8 pad14[0xC];
    u16 h20;
    s16 h22;
    s32 x24;
    u8 x28;
    u8 pad29;
    u16 h2A;
    u16 h2C;
    u16 h2E;
} T;
typedef struct { T *t; s32 x4; s32 x8; } A;
typedef struct { s16 prev, next, fnext, fprev; u16 off, size; void *owner; } Blk_Tex_Upload_0_00175CD0;
typedef union { u128 q; struct { u32 a; u32 b; u64 c; } s; } Tag;
typedef struct N { s32 x0; struct N *next; } N;
typedef struct { N *head; s32 x4; } B_Tex_UploadQueued_1_00176350;
typedef struct E { s32 a; struct E *next; u128 *pkt; s32 pad; } E;
typedef struct { E *head; E *tail; } B_Tex_FlushLayer_0_00176440;
typedef union { u128 q; u64 d[2]; } Q;
typedef struct { u64 pad:14; u64 lv:6; u64 ty:6; u64 rest:38; } A0;
typedef struct { u16 lo:4; u16 ty:6; u16 hi:6; } C;
typedef struct { u8 lv:6; u8 hi:2; } B_Tex_SetTex0_1_00176550;
typedef struct { GsTexture0 t0; GsTexture1 t1; } TexRegs;
typedef struct { u32 a10; u32 a14; u32 a18; u16 a1C; u16 a1E; u16 a20; u16 a22; s32 a24; } TexInfo;
typedef union { u8 raw[0x20]; TexInfo t; } U_TexInfo;
typedef struct { u8 pad[0x22]; s16 x22; } Owner_Vram_Reset_0_001769C0;
typedef struct { s16 prev, next, fnext, fprev; u16 off, size; Owner_Vram_Reset_0_001769C0 *owner; } Blk_Vram_Reset_0_001769C0;
typedef struct { u64 a; u64 b; char p10[0x18]; u8 kind; } Obj;
typedef struct { u8 pad[0x28]; u8 type; } Owner_Vram_AllocForTex_0_00176BF0;
typedef struct {
    s16 prev, next, fnext, fprev;
    u16 off, size;
    Owner_Vram_AllocForTex_0_00176BF0 *owner;
} Blk_Vram_AllocForTex_0_00176BF0;
typedef struct { s16 n0; s16 p2; s16 n4; s16 p6; s32 pad8; s32 used; } L;
typedef struct { u8 pad[0x4C]; s32 x4C; } Q50;
typedef struct { u8 pad[0x10]; s8 **x10; u8 pad14[8]; s16 x1C; s16 x1E; u16 x20; s16 x22; s32 x24; u8 b0:3; u8 pad29[7]; } E30;
typedef struct {
    s32 x0;
    s32 x4;
    s16 x8, xA, xC, xE;
} G;
extern s16 D_00222A1A[];
extern s32 gTextureBss_004830E0[];
extern s32 gTextureBss_004830E4[];
extern s32 gTextureBss_004830E8[];
extern s32 gTextureBss_004830EC[];
extern volatile s16 gTextureBss_004830DC[];
extern s16 D_004830DE[];
extern Blk_Tex_Upload_0_00175CD0 gVramBlocks_0047F0C0[];
extern U_TexInfo gTextureBss_00438A10;
extern u8 gTextureBss_00438A30[];
extern B_Tex_UploadQueued_1_00176350 gTextureBss_00438A70[];
extern E gTextureBss_0043F080[];
extern s32 gTextureBss_00438A14[];
extern s32 gTextureBss_00438A18[];
extern s32 gTextureSbss_0020200C;
extern u64 gTextureSbss_00202010;
extern volatile u16 gTextureBss_00438A1C[];
extern s32 gTextureBss_004830F0[];
extern s32 D_004830F4[];
extern s16 gTextureBss_004830D0[];
extern s16 D_004830D2[];
extern s16 gTextureBss_004830D4[];
extern s16 D_004830D6[];
extern s16 gTextureBss_004830D8[];
extern s16 D_004830DA[];
extern G gTextureBss_004830C0;
extern E30 gTextureHashBss_004800C0[];
void Tex_Upload_0_00175CD0(A *a0);
void Tex_UploadQueued_1_00176350(void);
void Tex_FlushLayer_0_00176440(u32 a);
void Tex_SetTex0_1_00176550(s8 *arg0, s32 arg1, s8 *arg2);
void Tex_CalcVramSize_0_00176710(GsTexture0 t0, GsTexture1 t1);
void Tex_UploadQueuedWrap_0_00176A40(s32 arg0, s32 arg1);
void Tex_Bind_1_00176B10(Obj *o);
u16 Vram_AllocForTex_0_00176BF0(Owner_Vram_AllocForTex_0_00176BF0 *arg0, u16 arg1);
void Vram_FreeBlock_0_00177380(s16 i);
s16 Tex_Release_1_00177570(E30 *p);
void GsPkt_AddRegData_1_001541F0(s32, Bbuf);
u128* GsPkt_AllocDirect_1_001543A0(s32);
void GsPkt_PushTag_1_00154310(s32);
u128* GsPkt_Alloc_3_00154A80(s32);
s32 Vram_AllocBlock_1_00176FB0(s32);
void FlushCache(s32);
void memset(s32 *, s32, s32);
void GsPkt_SetReg_3_001543E0(s32 a, u64 b);

/* Tex_Upload_0_00175CD0 */
/* Tex_Upload_0_00175CD0 */
#define gTextureBss_004830DC gTextureBss_004830DC[0]
#define D_004830DE D_004830DE[0]

void Tex_Upload_0_00175CD0(A *a0) {
    s32 h;
    s32 d;
    T *t;
    s32 base;
    M *m;
    s32 dbp;
    u32 dbw;
    s32 *o;
    u32 off;
    s16 n;
    s16 f;
    u16 v;
    Bbuf bb1;
    Bbuf bb2;
    Bbuf bb3;
    Tag tag;
    Tag *p;

    t = a0->t;
    if (t == NULL) return;
    if (t->t1.MXL != 0 && D_00222A1A[0] != -1) {
        t->t1.LCM = 1;
        t->t1.K = *(volatile s16 *)D_00222A1A << 4;
    } else {
        t->t1.LCM = 0;
        t->t1.K = 0;
    }
    if ((t->x28 & 7) == 1) {
        if (t->h22 != -1) {
            gTextureBss_004830E8[0]++;
            gTextureBss_004830EC[0]++;
            GsPkt_BeginADDirect_1_001542D0();
            GsPkt_AddRegData_1_001541F0(0x14, *(Bbuf *)&t->t1);
            GsPkt_AddRegData_1_001541F0(6, *(Bbuf *)&t->t0);
            GsPkt_EndADDirect_1_00154230();
            n = t->h22;
            if (n != gTextureBss_004830DC) {
                D_004830DE--;
                if (n == gVramBlocks_0047F0C0[n].fnext) {
                    gTextureBss_004830DC = -1;
                } else {
                    gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].fnext].fprev = gVramBlocks_0047F0C0[n].fprev;
                    gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].fprev].fnext = gVramBlocks_0047F0C0[n].fnext;
                    if (gTextureBss_004830DC == n) gTextureBss_004830DC = gVramBlocks_0047F0C0[n].fnext;
                }
                D_004830DE++;
                f = gTextureBss_004830DC;
                if (f == -1) {
                    gTextureBss_004830DC = n;
                    gVramBlocks_0047F0C0[n].fnext = n;
                    gVramBlocks_0047F0C0[n].fprev = n;
                } else {
                    gVramBlocks_0047F0C0[n].fnext = f;
                    gVramBlocks_0047F0C0[n].fprev = gVramBlocks_0047F0C0[f].fprev;
                    gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].fnext].fprev = n;
                    gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].fprev].fnext = n;
                    gTextureBss_004830DC = n;
                }
            }
        } else {
            v = Vram_AllocForTex_0_00176BF0(t, (u32)(t->h2A + t->h2E + 15) >> 4);
            t->h22 = v;
            off = gVramBlocks_0047F0C0[v].off;
            base = t->x10->x0 + t->x24;
            m = (M *)(t->h20 * 0x50 + (t->x10->x0 + t->x24) + 0x10);
            d = t->x10->x4 - t->x10->x0;
            h = (t->h2C + 15) >> 4;
            dbp = off + ((t->h2E + 15) >> 4);
            bb1 = m->bb;
            GsPkt_BeginADDirect_1_001542D0();
            bb1.DBP = dbp;
            dbw = bb1.DBW;
            GsPkt_AddRegData_1_001541F0(0x50, bb1);
            GsPkt_EndADDirect_1_00154230();
            p = (Tag *)GsPkt_AllocDirect_1_001543A0(1);
            tag.s.a = 0x50000000;
            tag.s.b = d + (base + m->off[0]);
            tag.s.c = 0;
            *p = tag;
            GsPkt_Nop_2_00154390();
            for (o = (s32 *)m; o[3] != 0; o++) {
                dbp += h;
                h >>= 2;
                if (h == 0) h = 1;
                dbw >>= 1;
                if (dbw == 0) dbw = 1;
                bb2 = m->bb;
                GsPkt_BeginADDirect_1_001542D0();
                bb2.DBP = dbp;
                bb2.DBW = dbw;
                GsPkt_AddRegData_1_001541F0(0x50, bb2);
                GsPkt_EndADDirect_1_00154230();
                p = (Tag *)GsPkt_AllocDirect_1_001543A0(1);
                tag.s.a = 0x50000000;
                tag.s.b = d + (base + o[3]);
                tag.s.c = 0;
                *p = tag;
                GsPkt_Nop_2_00154390();
            }
            if (m->x24 != 0) {
                bb3 = m->pb;
                GsPkt_BeginADDirect_1_001542D0();
                bb3.DBP = off;
                GsPkt_AddRegData_1_001541F0(0x50, bb3);
                GsPkt_EndADDirect_1_00154230();
                p = (Tag *)GsPkt_AllocDirect_1_001543A0(1);
                tag.s.a = 0x50000000;
                tag.s.b = d + (base + m->x24);
                tag.s.c = 0;
                *p = tag;
                GsPkt_Nop_2_00154390();
            }
            GsPkt_BeginADDirect_1_001542D0();
            GsPkt_AddRegData_1_001541F0(0x14, *(Bbuf *)&t->t1);
            t->t0.TBP0 = off + ((t->h2E + 15) >> 4);
            t->t0.CBP = off;
            if (m->x24 != 0) {
                t->t0.CLD = 2;
                GsPkt_AddRegData_1_001541F0(6, *(Bbuf *)&t->t0);
                t->t0.CLD = 4;
            } else {
                t->t0.CLD = 0;
                GsPkt_AddRegData_1_001541F0(6, *(Bbuf *)&t->t0);
            }
            GsPkt_EndADDirect_1_00154230();
            gTextureBss_004830E8[0]++;
            gTextureBss_004830EC[0]++;
            gTextureBss_004830E0[0]++;
            gTextureBss_004830E4[0]++;
        }
    }
    GsPkt_PushTag_1_00154310(a0->x8);
}
#undef gTextureBss_004830DC
#undef D_004830DE

/* Tex_UploadQueued_1_00176350 */

void Tex_UploadQueued_1_00176350(void) {
    u32 i;
    u32 j;
    N *p;

    GsPkt_CloseChain_1_001549D0();
    for (i = 0; i < 0x33; i++) {
        if (gTextureBss_00438A30[i] != 0) {
            for (j = i * 0x40; j < i * 0x40 + 0x40; j++) {
                p = gTextureBss_00438A70[j].head;
                while (p != NULL) {
                    Tex_Upload_0_00175CD0(p);
                    p = p->next;
                }
            }
        }
    }
}

/* Tex_FlushLayer_0_00176440 */

void Tex_FlushLayer_0_00176440(u32 a) {
    u32 v = GsPkt_GetLayerCount_0_00155A90();
    u64 key = (u64)a + ((u64)v << 32);
    E *e;
    E **t;
    B_Tex_FlushLayer_0_00176440 *b;
    Q *p;
    Q q;

    if (gTextureSbss_00202010 != key) {
        gTextureSbss_00202010 = key;
        b = &gTextureBss_00438A70[v];
        t = &b->tail;
        e = &gTextureBss_0043F080[gTextureSbss_0020200C];
        gTextureBss_00438A30[v >> 6] = 1;
        GsPkt_CloseChain_1_001549D0();
        p = (Q *)GsPkt_Alloc_3_00154A80(1);
        q.q = 0;
        q.d[0] = 0x10000000;
        *p = q;
        e->a = a;
        e->pkt = (u128 *)p;
        if (*t) (*t)->next = e;
        *t = e;
        if (b->head == 0) b->head = e;
        gTextureSbss_0020200C++;
    }
}

/* Tex_SetTex0_1_00176550 */

void Tex_SetTex0_1_00176550(s8 *arg0, s32 arg1, s8 *arg2) {
    M2C_FIELD(arg0, u64 *, 0) = M2C_FIELD(arg2, u64 *, 0x40);
    M2C_FIELD(arg0, u64 *, 8) = M2C_FIELD(arg2, u64 *, 0x48);
    Tex_CalcVramSize_0_00176710(M2C_FIELD(arg0, GsTexture0 *, 0), M2C_FIELD(arg0, GsTexture1 *, 8));
    if (M2C_FIELD(arg2, s32 *, 0x24) == 0) {
        gTextureBss_00438A18[0] = 0;
    }
    M2C_FIELD(arg0, s16 *, 0x2A) = (s32)gTextureBss_00438A10.t.a10;
    M2C_FIELD(arg0, s16 *, 0x2C) = gTextureBss_00438A14[0];
    M2C_FIELD(arg0, s16 *, 0x2E) = gTextureBss_00438A18[0];
    M2C_FIELD(arg2, s8 **, 0x38) = arg0;
    ((B_Tex_SetTex0_1_00176550 *)(arg2 + 0x2E))->lv = gTextureBss_00438A1C[0] >> 6;
    if (((B_Tex_SetTex0_1_00176550 *)(arg2 + 0x2E))->lv <= 0) {
        ((B_Tex_SetTex0_1_00176550 *)(arg2 + 0x2E))->lv = 1;
    }
    if (((A0 *)arg0)->ty == 0x13 || ((A0 *)arg0)->ty == 0x14) {
        if (((B_Tex_SetTex0_1_00176550 *)(arg2 + 0x2E))->lv < 2) {
            ((B_Tex_SetTex0_1_00176550 *)(arg2 + 0x2E))->lv = 2;
        }
    }
    ((A0 *)arg0)->lv = gTextureBss_00438A1C[0] >> 6;
    if (((A0 *)arg0)->lv == 0) {
        ((A0 *)arg0)->lv = 1;
    }
    if (((C *)(arg0 + 2))->ty == 0x13 || ((C *)(arg0 + 2))->ty == 0x14) {
        if (((A0 *)arg0)->lv < 2) {
            ((A0 *)arg0)->lv = 2;
        }
    }
}

/* Tex_CalcVramSize_0_00176710 */

void Tex_CalcVramSize_0_00176710(GsTexture0 t0, GsTexture1 t1) {
    u32 s;
    u32 n;

    gTextureBss_00438A10.t.a1E = t0.TH;
    gTextureBss_00438A10.t.a1E = 1 << gTextureBss_00438A10.t.a1E;
    gTextureBss_00438A10.t.a1C = 1 << t0.TW;
    switch (t0.PSM) {
    case 0:
    case 0x30:
        gTextureBss_00438A10.t.a24 = 32;
        break;
    case 1:
    case 0x31:
        gTextureBss_00438A10.t.a24 = 24;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        gTextureBss_00438A10.t.a24 = 16;
        break;
    case 0x13:
        gTextureBss_00438A10.t.a24 = 8;
        break;
    case 0x1B:
    case 0x14:
        gTextureBss_00438A10.t.a24 = 4;
        break;
    case 0x24:
    case 0x2C:
        break;
    }
    gTextureBss_00438A10.t.a14 = (gTextureBss_00438A10.t.a24 * (gTextureBss_00438A10.t.a1C * gTextureBss_00438A10.t.a1E) / 8 + 15) / 16;
    s = gTextureBss_00438A10.t.a14;
    gTextureBss_00438A10.t.a10 = s;
    if (t1.MXL != 0) {
        n = t1.MXL;
        while (n--) {
            s >>= 2;
            gTextureBss_00438A10.t.a10 += s;
        }
    }
    if (gTextureBss_00438A10.t.a24 == 4) {
        if (t0.CPSM == 0) {
            gTextureBss_00438A10.t.a18 = 4;
        } else {
            gTextureBss_00438A10.t.a18 = 2;
        }
        gTextureBss_00438A10.t.a20 = 8;
        gTextureBss_00438A10.t.a22 = 2;
    } else if (gTextureBss_00438A10.t.a24 == 8) {
        if (t0.CPSM == 0) {
            gTextureBss_00438A10.t.a18 = 0x40;
        } else {
            gTextureBss_00438A10.t.a18 = 0x20;
        }
        gTextureBss_00438A10.t.a20 = 16;
        gTextureBss_00438A10.t.a22 = 16;
    } else {
        gTextureBss_00438A10.t.a18 = 0;
        gTextureBss_00438A10.t.a20 = 0;
        gTextureBss_00438A10.t.a22 = 0;
    }
}

/* Vram_Reset_0_001769C0 */
void Vram_Reset_0_001769C0(void) {
    s32 b;
    gTextureBss_004830E8[0] = 0;
    gTextureBss_004830E0[0] = 0;
    b = gTextureBss_004830DC[0];
    if (b != -1) {
        do {
            ((Blk_Vram_Reset_0_001769C0 *)gVramBlocks_0047F0C0)[b].owner->x22 = -1;
            Vram_AllocBlock_1_00176FB0(b);
        } while ((b = gTextureBss_004830DC[0]) != -1);
    }
}

/* Tex_UploadQueuedWrap_0_00176A40 */

void Tex_UploadQueuedWrap_0_00176A40(s32 arg0, s32 arg1) {
    (*gTextureBss_004830F0) = 0;
    (*D_004830F4) = 0;
    Tex_UploadQueued_1_00176350();
}

/* Tex_BeginFrame_0_00176A60 */

void Tex_BeginFrame_0_00176A60(void) {
    (*D_004830F4) = 0;
    (*gTextureBss_004830F0) = 1;
    FlushCache(0);
    Dma_SprInit_1_00178D20();
    Dma_SprClear_1_00178C00((s32) gTextureBss_00438A70, 0x6610U);
    Dma_SprClear_1_00178C00((s32) gTextureBss_0043F080, 0x40000U);
    gTextureSbss_0020200C = 0;
    gTextureSbss_00202010 = 0;
    memset(gTextureBss_00438A30, 0, 0x33);
}

/* Tex_FlushAll_1_00176AE0 */
void Tex_FlushAll_1_00176AE0(void) {
    Tex_FlushLayer_0_00176440(0);
    GsPkt_CloseChain_1_001549D0();
}

/* Tex_Bind_1_00176B10 */

void Tex_Bind_1_00176B10(Obj *o)
{
    if (!o)
        return;
    if ((o->kind & 7) == 3) {
        gTextureBss_004830E8[0]++;
        gTextureBss_004830EC[0]++;
        GsPkt_BeginAD_3_001545D0();
        GsPkt_SetReg_3_001543E0(0x14, o->b);
        GsPkt_SetReg_3_001543E0(6, o->a);
        GsPkt_EndAD_3_00154420();
        gTextureSbss_00202010 = 0;
        D_004830F4[0] = 1;
    } else {
        D_004830F4[0] = 2;
        Tex_FlushLayer_0_00176440((u32)o);
    }
}

/* Tex_BindFlush_1_00176BC0 */
void Tex_BindFlush_1_00176BC0(s32 arg0) {
    Tex_Bind_1_00176B10((void *) arg0);
    GsPkt_CloseChain_1_001549D0();
}

/* Vram_AllocForTex_0_00176BF0 */
#define gTextureBss_004830D0 (*(volatile s16 *)gTextureBss_004830D0)
#define D_004830D2 D_004830D2[0]
#define gTextureBss_004830D4 gTextureBss_004830D4[0]
#define D_004830D6 D_004830D6[0]
#define gTextureBss_004830D8 gTextureBss_004830D8[0]
#define gTextureBss_004830DC ((s16 *)gTextureBss_004830DC)[0]
#define D_004830DE D_004830DE[0]

u16 Vram_AllocForTex_0_00176BF0(Owner_Vram_AllocForTex_0_00176BF0 *arg0, u16 arg1) {
    u16 size;
    s32 b;
    s16 first;
    s16 t;
    s16 s;
    s32 n;
    s16 h;

    size = (arg1 + 0x1F) & ~0x1F;
    b = gTextureBss_004830D8;
    first = b;
    if (first != -1) {
        do {
            if (!(gVramBlocks_0047F0C0[b].size < size)) goto found;
            b = gVramBlocks_0047F0C0[b].fnext;
        } while (b != first);
    }
    b = gTextureBss_004830DC;
    if (b != -1) {
        do {
            s = b;
            b = gVramBlocks_0047F0C0[b].fprev;
            if ((((Owner_Vram_AllocForTex_0_00176BF0 *)gVramBlocks_0047F0C0[b].owner)->type & 7) != 3) {
                t = Vram_AllocBlock_1_00176FB0((s16)b);
                b = gVramBlocks_0047F0C0[s].fprev;
                if (size < gVramBlocks_0047F0C0[t].size) {
                    b = t;
                    goto found;
                }
            }
            if (gTextureBss_004830DC == -1) break;
        } while (b != gTextureBss_004830DC || (((Owner_Vram_AllocForTex_0_00176BF0 *)gVramBlocks_0047F0C0[b].owner)->type & 7) != 3);
    }
found:
    n = gTextureBss_004830D0;
    D_004830D2--;
    if (n == gVramBlocks_0047F0C0[n].prev) {
        gTextureBss_004830D0 = -1;
    } else {
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].prev].next = gVramBlocks_0047F0C0[n].next;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].next].prev = gVramBlocks_0047F0C0[n].prev;
        if (gTextureBss_004830D0 == n) gTextureBss_004830D0 = gVramBlocks_0047F0C0[n].prev;
    }
    D_004830D6++;
    h = gTextureBss_004830D4;
    if (h == -1) {
        gTextureBss_004830D4 = n;
        gVramBlocks_0047F0C0[n].prev = n;
        gVramBlocks_0047F0C0[n].next = n;
    } else {
        gVramBlocks_0047F0C0[n].prev = b;
        gVramBlocks_0047F0C0[n].next = gVramBlocks_0047F0C0[b].next;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].prev].next = n;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].next].prev = n;
        if (h == b) gTextureBss_004830D4 = n;
    }
    gVramBlocks_0047F0C0[n].off = gVramBlocks_0047F0C0[b].off;
    gVramBlocks_0047F0C0[n].size = size;
    gVramBlocks_0047F0C0[b].off += size;
    gVramBlocks_0047F0C0[b].size -= size;
    D_004830DE++;
    h = gTextureBss_004830DC;
    if (h == -1) {
        gTextureBss_004830DC = n;
        gVramBlocks_0047F0C0[n].fnext = n;
        gVramBlocks_0047F0C0[n].fprev = n;
    } else {
        gVramBlocks_0047F0C0[n].fnext = h;
        gVramBlocks_0047F0C0[n].fprev = gVramBlocks_0047F0C0[h].fprev;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].fnext].fprev = n;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[n].fprev].fnext = n;
        gTextureBss_004830DC = n;
    }
    gVramBlocks_0047F0C0[n].owner = arg0;
    return n;
}
#undef gTextureBss_004830DC
#undef gTextureBss_004830D0
#undef D_004830D2
#undef gTextureBss_004830D4
#undef D_004830D6
#undef gTextureBss_004830D8
#undef D_004830DE

/* text_00176FB0 */
/* The matching attempt is wip/Vram_AllocBlock_1_00176FB0.c. */
#if 0 /* best-effort C, not built (a file of its own, with its own declarations): does what the asm does, does not match */
/* NEAR Vram_AllocBlock_1_00176FB0: 184 of 241 words differ positionally (meaningless with len diff) (built 237 vs 241); difflib: 11 opcode-level
 * diffs, 121 instrs differ incl. registers (prev: 159 words, len-1, 15 opcode diffs).
 * Fixed: s16 return type (no sext at return), s32 n (no sext of n at Vram_FreeBlock_0_00177380(n)),
 * s32 param copied to a u32 local a0 after i = x (gives retail s2=i, s1=a0).
 * Still differs: a0 copy is scheduled at entry (retail: bne delay slot), base address C4 kept in a3 and
 * i*16 in a2 in retail; this cascades into register names in every branch; 4 missing
 * instrs: retail recomputes n*16 in branch 2 and &D[i].next in branch 3 (reg pressure), plus pad nops.
 * Tried: perm of all 6 local decls (no effect), Owner **po pointer, inline body wrapper,
 * a0 copy positions/types (s32/u32/u16/void*), fnext compare order. */
#include "m2c.h"
typedef struct { u8 pad[0x22]; s16 x22; } Owner;
typedef struct {
    s16 prev, next, fnext, fprev;
    u16 off, size;
    Owner *owner;
} Blk;
extern Blk gVramBlocks_0047F0C0[];
extern s16 gTextureBss_004830D8[];
extern s16 D_004830DA[];
extern s16 gTextureBss_004830DC[];
extern s16 D_004830DE[];
void Vram_FreeBlock_0_00177380(s32);

s16 Vram_AllocBlock_1_00176FB0(s32 x) {
    s16 i;
    u32 a0;
    Owner *o;
    s32 n;
    Owner *on;
    s32 p;
    s16 h;

    i = x;
    a0 = x;
    o = gVramBlocks_0047F0C0[i].owner;
    D_004830DE[0]--;
    if (i == gVramBlocks_0047F0C0[i].fnext) {
        gTextureBss_004830DC[0] = -1;
    } else {
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fnext].fprev = gVramBlocks_0047F0C0[i].fprev;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fprev].fnext = gVramBlocks_0047F0C0[i].fnext;
        if (gTextureBss_004830DC[0] == i) gTextureBss_004830DC[0] = gVramBlocks_0047F0C0[i].fnext;
    }
    n = gVramBlocks_0047F0C0[i].next;
    on = gVramBlocks_0047F0C0[n].owner;
    if ((on != NULL || n == 0) && (gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].owner != NULL || i == gVramBlocks_0047F0C0[i].prev)) {
        D_004830DA[0]++;
        h = gTextureBss_004830D8[0];
        if (h == -1) {
            gTextureBss_004830D8[0] = a0;
            gVramBlocks_0047F0C0[i].fnext = a0;
            gVramBlocks_0047F0C0[i].fprev = a0;
        } else {
            gVramBlocks_0047F0C0[i].fnext = h;
            gVramBlocks_0047F0C0[i].fprev = gVramBlocks_0047F0C0[h].fprev;
            gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fnext].fprev = a0;
            gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fprev].fnext = a0;
            gTextureBss_004830D8[0] = a0;
        }
        gVramBlocks_0047F0C0[i].owner = NULL;
        i = a0;
    } else if (on == NULL && n != 0 && gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].owner == NULL && i != gVramBlocks_0047F0C0[i].prev) {
        p = gVramBlocks_0047F0C0[i].prev;
        gVramBlocks_0047F0C0[p].off -= gVramBlocks_0047F0C0[i].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].size += gVramBlocks_0047F0C0[i].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].off -= gVramBlocks_0047F0C0[n].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].size += gVramBlocks_0047F0C0[n].size;
        i = gVramBlocks_0047F0C0[i].prev;
        Vram_FreeBlock_0_00177380(n);
        Vram_FreeBlock_0_00177380(a0);
    } else if (on == NULL && n != 0) {
        gVramBlocks_0047F0C0[n].size += gVramBlocks_0047F0C0[i].size;
        i = gVramBlocks_0047F0C0[i].next;
        Vram_FreeBlock_0_00177380(a0);
    } else if (gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].owner == NULL && i != gVramBlocks_0047F0C0[i].prev) {
        p = gVramBlocks_0047F0C0[i].prev;
        gVramBlocks_0047F0C0[p].off -= gVramBlocks_0047F0C0[i].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].size += gVramBlocks_0047F0C0[i].size;
        i = gVramBlocks_0047F0C0[i].prev;
        Vram_FreeBlock_0_00177380(a0);
    }
    o->x22 = -1;
    return i;
}
#endif
INCLUDE_ASM(Vram_AllocBlock_1_00176FB0);

/* Vram_FreeBlock_0_00177380 */
/* Vram_FreeBlock_0_00177380 */

void Vram_FreeBlock_0_00177380(s16 i) {

    if (gVramBlocks_0047F0C0[i].owner == NULL) {
        D_004830DA[0]--;
        if (i == gVramBlocks_0047F0C0[i].fnext) {
            gTextureBss_004830D8[0] = -1;
        } else {
            gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fnext].fprev = gVramBlocks_0047F0C0[i].fprev;
            gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fprev].fnext = gVramBlocks_0047F0C0[i].fnext;
            if (gTextureBss_004830D8[0] == i) gTextureBss_004830D8[0] = gVramBlocks_0047F0C0[i].fnext;
        }
    }
    D_004830D6[0]--;
    if (i == gVramBlocks_0047F0C0[i].prev) {
        gTextureBss_004830D4[0] = -1;
    } else {
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].next = gVramBlocks_0047F0C0[i].next;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].next].prev = gVramBlocks_0047F0C0[i].prev;
        if (gTextureBss_004830D4[0] == i) gTextureBss_004830D4[0] = gVramBlocks_0047F0C0[i].prev;
    }
    D_004830D2[0]++;
    if (gTextureBss_004830D0[0] == -1) {
        gTextureBss_004830D0[0] = i;
        gVramBlocks_0047F0C0[i].prev = i;
        gVramBlocks_0047F0C0[i].next = i;
    } else {
        gVramBlocks_0047F0C0[i].prev = gTextureBss_004830D0[0];
        gVramBlocks_0047F0C0[i].next = gVramBlocks_0047F0C0[gTextureBss_004830D0[0]].next;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].next = i;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].next].prev = i;
        gTextureBss_004830D0[0] = i;
    }
    gVramBlocks_0047F0C0[i].owner = NULL;
}

/* Tex_Release_1_00177570 */

s16 Tex_Release_1_00177570(E30 *p) {
    s16 idx = p - gTextureHashBss_004800C0;
    Q50 *q;
    if (p->b0 == 1) {
        { u32 t = p->x20 * 0x50; q = (Q50 *)(t + (s32)(*p->x10 + p->x24)); }
        q->x4C--;
        if (q->x4C > 0) {
            return q->x4C;
        }
    }
    gTextureBss_004830C0.xE--;
    if (idx == gTextureHashBss_004800C0[idx].x1C) {
        gTextureBss_004830C0.xC = -1;
    } else {
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[idx].x1C].x1E = gTextureHashBss_004800C0[idx].x1E;
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[idx].x1E].x1C = gTextureHashBss_004800C0[idx].x1C;
        if (gTextureBss_004830C0.xC == idx) gTextureBss_004830C0.xC = gTextureHashBss_004800C0[idx].x1C;
    }
    gTextureBss_004830C0.xA++;
    if (gTextureBss_004830C0.x8 == -1) {
        gTextureBss_004830C0.x8 = idx;
        gTextureHashBss_004800C0[idx].x1C = idx;
        gTextureHashBss_004800C0[idx].x1E = idx;
    } else {
        gTextureHashBss_004800C0[idx].x1C = gTextureBss_004830C0.x8;
        gTextureHashBss_004800C0[idx].x1E = gTextureHashBss_004800C0[gTextureBss_004830C0.x8].x1E;
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[idx].x1C].x1E = idx;
        gTextureHashBss_004800C0[gTextureHashBss_004800C0[idx].x1E].x1C = idx;
    }
    p->b0 = 0;
    if (p->x22 != -1) Vram_AllocBlock_1_00176FB0(p->x22);
    return 0;
}

/* .bss */
E gTextureBss_0043F080[0x40000 / sizeof(E)] __attribute__((section(".bss")));
B_Tex_UploadQueued_1_00176350 gTextureBss_00438A70[0x6610 / sizeof(B_Tex_UploadQueued_1_00176350)] __attribute__((section(".bss")));
u8 gTextureBss_00438A30[0x40] __attribute__((section(".bss")));
U_TexInfo gTextureBss_00438A10 __attribute__((section(".bss")));
