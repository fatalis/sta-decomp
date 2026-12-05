#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "sdk/eetypes.h"

#define SCE_GIF_CLEAR_TAG(tp) (*(u_long128 *)(tp) = 0)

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
    u_long pmode;
    u_long smode2;
    tGS_DISPFB2 dispfb;
    u_long display;
    u_long bgcolor;
} sceGsDispEnv;

/* each GS register value is followed by its register address */
typedef struct {
    tGS_FRAME_1 frame1;
    u_long frame1addr;
    tGS_ZBUF_1 zbuf1;
    u_long zbuf1addr;
    tGS_XYOFFSET_1 xyoffset1;
    u_long xyoffset1addr;
    u_long scissor1;
    u_long scissor1addr;
    u_long prmodecont;
    u_long prmodecontaddr;
    u_long colclamp;
    u_long colclampaddr;
    u_long dthe;
    u_long dtheaddr;
    u_long test1;
    u_long test1addr;
} sceGsDrawEnv1;

typedef struct {
    u_long testa;
    u_long testaaddr;
    tGS_PRIM prim;
    u_long primaddr;
    u_long rgbaq;
    u_long rgbaqaddr;
    u_long xyz2a;
    u_long xyz2aaddr;
    u_long xyz2b;
    u_long xyz2baddr;
    u_long testb;
    u_long testbaddr;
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
    u_long bitbltbuf;
    u_long bitbltbufaddr;
    u_long trxpos;
    u_long trxposaddr;
    u_long trxreg;
    u_long trxregaddr;
    u_long trxdir;
    u_long trxdiraddr;
    sceGifTag giftag1;
} sceGsLoadImage;

int sceGsExecLoadImage(sceGsLoadImage *lp, const void *srcaddr);
sceGsGParam *sceGsGetGParam(void);
void sceGsPutDispEnv(sceGsDispEnv *disp);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsResetGraph(short mode, short inter, short omode, short ffmd);
void sceGsResetPath(void);
int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h,
        unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int z);
void sceGsSetDefDBuff(
        sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefLoadImage(
        sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSwapDBuff(sceGsDBuff *db, int id);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
short sceGszbufaddr(short psm, short w, short h);
#endif
