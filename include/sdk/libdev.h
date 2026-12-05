#ifndef LIBDEV_H
#define LIBDEV_H

typedef struct {
    unsigned int row[4];
    unsigned int col[4];
    unsigned int mask;
    unsigned int code;
    unsigned int stat;
    unsigned short itop;
    unsigned short itops;
    unsigned short mark;
    unsigned short num;
    unsigned char error;
    unsigned char cycle_length;
    unsigned char write_length;
    unsigned char mode;
} sceDevVif0Cnd;

typedef struct {
    unsigned int vf[32][4];
    unsigned int status;
    unsigned int mac;
    unsigned int clipping;
    unsigned int r;
    unsigned int i;
    unsigned int q;
    unsigned short vi[16];
} sceDevVu0Cnd;

int sceDevVif0Continue(void);
unsigned int sceDevVif0GetErr(void);
int sceDevVif0GetRegs(sceDevVif0Cnd *cnd);
int sceDevVif0GetStat(void);
int sceDevVif0Pause(int mode);
unsigned int sceDevVif0PutErr(unsigned int me0, unsigned int me1, unsigned int mii);
int sceDevVif0PutFifo(void *src, int qwc);
void sceDevVif0Reset(void);
int sceDevVu0Continue(void);
int sceDevVu0GetCtx(sceDevVu0Cnd *cnd);
int sceDevVu0GetDbf(void);
int sceDevVu0GetStat(void);
int sceDevVu0GetStop(void);
unsigned int sceDevVu0GetTpc(void);
int sceDevVu0IsRunning(void);
void sceDevVu0Pause(void);
int sceDevVu0PutCtx(sceDevVu0Cnd *cnd);
void sceDevVu0PutDbf(int on);
void sceDevVu0PutStop(int on);
int sceDevVu0Reset(void);
void sceDevVu0Start(unsigned int addr);
#endif
