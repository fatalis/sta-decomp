#include "game/sound.h"
#include "sdk/eekernel.h"
#include "sdk/stdlib.h"

u16 strm_drv_active;
/* volatile: retail reads it from memory each time it is named, in source order. */
volatile s32 sound_driver_flush_sbss_00202308;

s32 SndDrv_FlushEffects(void) {
    FlushCache(0);
    sound_driver_flush_sbss_00202308 = 0x3FFF;
    {
        s32 volume = sound_driver_flush_sbss_00202308;

        SndDrv_CallArgs(5, 1, 0x50000, volume, volume);
    }
    strm_drv_active = 0;
    FlushCache(0);
    return 1;
}

void SndDrv_SetPortParam(s32 port, s32 iop_addr, s32 size) {
    if (port < 0 || port >= 4) {
        return;
    }
    if (iop_addr) {
        bgm_ports[port].iop_addr = iop_addr;
        bgm_ports[port].iop_size = size;
    }
}

void SndDrv_SetReverb(s32 a, s32 b, s32 c) {
    SndDrv_CallArgs(3, 1, 0x20D0000, a, b, c);
}

void SndDrv_AllocBuffer(void) {
    if (bgm_dma_alloc != 0) {
        return;
    }
    bgm_dma_alloc = (s32)malloc(0x8040);
    bgm_dma_buf = (u8 *)((bgm_dma_alloc + 0x3F) & ~0x3F);
    bgm_state.unk_00 = 0x40000;
    bgm_state.unk_10 = 0x8000;
    bgm_state.unk_14 = 0x2000;
    bgm_dma_buf_size = 0x8000;
}
