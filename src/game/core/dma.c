#include "game/dma.h"
#include "game/core.h"
#include "sdk/string.h"
#include "sdk/eeregs.h"
#define SPR 0x70000000

s32 dma_zero_buf[0xc00];

/* PORTING: these move data through the scratchpad (SPR) with the toSPR/fromSPR DMA channels and
   wait on the hardware. On a host Dma_SprCopy is memmove (callers such as PoolList shift
   overlapping ranges) and Dma_SprClear is memset to 0: every caller runs Dma_SprInit, which loads
   the scratchpad with zeros, just before it. */
static inline void Dma_Wait(void) {
    DMA_WAIT_CPCOND0();
}

/* qwc quadwords from src to dst through the scratchpad */
void Dma_SprCopy(void *dst_p, const void *src_p, u32 qwc) {
    u32 dst = (uptr)dst_p;
    u32 src = (uptr)src_p;

    while (qwc > 0x300) {
        *D_PCR = 0xFFFFFC00;
        *D_STAT = 0x200;
        *D9_MADR = src;
        src += 0x3000;
        *D9_QWC = 0x300;
        *D9_SADR = SPR;
        *D_PCR |= 0x200;
        *D9_CHCR = 0x101;
        Dma_Wait();
        *D_PCR = 0xFFFFFC00;
        qwc -= 0x300;
        *D_STAT = 0x100;
        *D8_MADR = dst;
        dst += 0x3000;
        *D8_QWC = 0x300;
        *D8_SADR = SPR;
        *D_PCR |= 0x100;
        *D8_CHCR = 0x100;
        Dma_Wait();
    }

    *D_PCR = 0xFFFFFC00;
    *D_STAT = 0x200;
    *D9_MADR = src;
    *D9_QWC = qwc;
    *D9_SADR = SPR;
    *D_PCR |= 0x200;
    *D9_CHCR = 0x101;
    src += qwc << 4;
    Dma_Wait();
    *D_PCR = 0xFFFFFC00;
    *D_STAT = 0x100;
    *D8_MADR = dst;
    *D8_QWC = qwc;
    *D8_SADR = SPR;
    *D_PCR |= 0x100;
    *D8_CHCR = 0x100;
    dst += qwc << 4;
    Dma_Wait();
}

/* fill size bytes at dst from the scratchpad */
void Dma_SprClear(void *dst_p, u32 size) {
    u32 dst = (uptr)dst_p;
    u32 qwc;

    while (size >= 0x3000) {
        *D_PCR = 0xFFFFFC00;
        *D_STAT = 0x100;
        *D8_MADR = dst;
        *D8_QWC = 0x300;
        *D8_SADR = SPR;
        *D_PCR |= 0x100;
        *D8_CHCR = 0x100;
        Dma_Wait();
        dst += 0x3000;
        size -= 0x3000;
    }

    if (size >= 0x10) {
        qwc = size >> 4;
        *D_PCR = 0xFFFFFC00;
        *D_STAT = 0x100;
        *D8_MADR = dst;
        *D8_QWC = qwc;
        *D8_SADR = SPR;
        *D_PCR |= 0x100;
        *D8_CHCR = 0x100;
        Dma_Wait();
    }
}

/* load the scratchpad from dma_zero_buf */
void Dma_SprInit(void) {
    *D_PCR = 0xFFFFFC00;
    *D_STAT = 0x200;
    *D9_MADR = (uptr)dma_zero_buf;
    *D9_QWC = 0x300;
    *D9_SADR = SPR;
    *D_PCR |= 0x200;
    *D9_CHCR = 0x101;
    Dma_Wait();
}

void Dma_ClearBuffer(void) {
    memset(dma_zero_buf, 0, sizeof(dma_zero_buf));
}
