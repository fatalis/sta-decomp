#ifndef LIBIPU_H
#define LIBIPU_H

typedef struct {
    unsigned int d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv;

void sceIpuInit(void);
void sceIpuRestartDMA(sceIpuDmaEnv *env);
void sceIpuStopDMA(sceIpuDmaEnv *env);
int sceIpuSync(int mode, unsigned short timeout);
#endif
