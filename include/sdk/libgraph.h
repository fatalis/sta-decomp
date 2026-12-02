#ifndef LIBGRAPH_H
#define LIBGRAPH_H

typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
    int (*sceGsVSCfunc)(int);
    int sceGsVSCid;
} sceGsGParam __attribute__((aligned(8)));

typedef struct {
    unsigned long long NLOOP : 15;
    unsigned long long EOP : 1;
    unsigned long long pad16 : 16;
    unsigned long long id : 14;
    unsigned long long PRE : 1;
    unsigned long long PRIM : 11;
    unsigned long long FLG : 2;
    unsigned long long NREG : 4;
    unsigned long long REGS0 : 4;
    unsigned long long REGS1 : 4;
    unsigned long long REGS2 : 4;
    unsigned long long REGS3 : 4;
    unsigned long long REGS4 : 4;
    unsigned long long REGS5 : 4;
    unsigned long long REGS6 : 4;
    unsigned long long REGS7 : 4;
    unsigned long long REGS8 : 4;
    unsigned long long REGS9 : 4;
    unsigned long long REGS10 : 4;
    unsigned long long REGS11 : 4;
    unsigned long long REGS12 : 4;
    unsigned long long REGS13 : 4;
    unsigned long long REGS14 : 4;
    unsigned long long REGS15 : 4;
} sceGifTag;

#define SCE_GIF_CLEAR_TAG(tp) (*(u_long128 *)(tp) = 0)

/* GS registers as records (eestruct.h), for the members written field by field. */
typedef struct {
    unsigned long long FBP : 9;
    unsigned long long FBW : 6;
    unsigned long long PSM : 5;
    unsigned long long p0 : 12;
    unsigned long long DBX : 11;
    unsigned long long DBY : 11;
    unsigned long long p1 : 10;
} tGS_DISPFB2;

typedef struct {
    unsigned long long FBP : 9;
    unsigned long long p0 : 7;
    unsigned long long FBW : 6;
    unsigned long long p1 : 2;
    unsigned long long PSM : 6;
    unsigned long long p2 : 2;
    unsigned long long FBMSK : 32;
} tGS_FRAME_1;

typedef struct {
    unsigned long long ZBP : 9;
    unsigned long long p0 : 15;
    unsigned long long PSM : 4;
    unsigned long long p1 : 4;
    unsigned long long ZMSK : 1;
    unsigned long long p2 : 31;
} tGS_ZBUF_1;

typedef struct {
    unsigned long long OFX : 16;
    unsigned long long p0 : 16;
    unsigned long long OFY : 16;
    unsigned long long p1 : 16;
} tGS_XYOFFSET_1;

typedef struct {
    unsigned long long PRIM : 3;
    unsigned long long IIP : 1;
    unsigned long long TME : 1;
    unsigned long long FGE : 1;
    unsigned long long ABE : 1;
    unsigned long long AA1 : 1;
    unsigned long long FST : 1;
    unsigned long long CTXT : 1;
    unsigned long long FIX : 1;
    unsigned long long p0 : 53;
} tGS_PRIM;

typedef struct {
    unsigned long pmode;
    unsigned long smode2;
    tGS_DISPFB2 dispfb;
    unsigned long display;
    unsigned long bgcolor;
} sceGsDispEnv;

/* each GS register value is followed by its register address */
typedef struct {
    tGS_FRAME_1 frame1;
    unsigned long frame1addr;
    tGS_ZBUF_1 zbuf1;
    unsigned long zbuf1addr;
    tGS_XYOFFSET_1 xyoffset1;
    unsigned long xyoffset1addr;
    unsigned long scissor1;
    unsigned long scissor1addr;
    unsigned long prmodecont;
    unsigned long prmodecontaddr;
    unsigned long colclamp;
    unsigned long colclampaddr;
    unsigned long dthe;
    unsigned long dtheaddr;
    unsigned long test1;
    unsigned long test1addr;
} sceGsDrawEnv1;

typedef struct {
    unsigned long testa;
    unsigned long testaaddr;
    tGS_PRIM prim;
    unsigned long primaddr;
    unsigned long rgbaq;
    unsigned long rgbaqaddr;
    unsigned long xyz2a;
    unsigned long xyz2aaddr;
    unsigned long xyz2b;
    unsigned long xyz2baddr;
    unsigned long testb;
    unsigned long testbaddr;
} sceGsClear;

typedef struct {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv1 draw0;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv1 draw1;
    sceGsClear clear1;
} sceGsDBuff;

typedef struct {
    sceGifTag giftag0;
    unsigned long bitbltbuf;
    unsigned long bitbltbufaddr;
    unsigned long trxpos;
    unsigned long trxposaddr;
    unsigned long trxreg;
    unsigned long trxregaddr;
    unsigned long trxdir;
    unsigned long trxdiraddr;
    sceGifTag giftag1;
} sceGsLoadImage;

void sceGsResetGraph(short mode, short inter, short omode, short ffmd);
sceGsGParam *sceGsGetGParam(void);
void sceGsResetPath(void);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
void sceGsPutDispEnv(sceGsDispEnv *disp);
short sceGszbufaddr(short psm, short w, short h);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h,
        unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int z);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsSetDefDBuff(
        sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff *db, int id);
int sceGsSyncV(int mode);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSetDefLoadImage(
        sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, const void *srcaddr);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
#endif
