#include "game/sound.h"
#include "sdk/eekernel.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/sifdev.h"

typedef ThreadParam TP;

#define SND_RPC_PTR                                                               \
    ((void *)(sizeof(uptr) == 4 ? (((uptr)snd_rpc_buf & 0x0FFFFFFF) | 0x20000000) \
                                : (uptr)snd_rpc_buf))

typedef char *va_list;

u16 strm_drv_active;
/* volatile: retail reads it from memory each time it is named, in source order. */
volatile s32 snd_effect_volume;
sceSifRpcClientData snd_rpc_client;
/* Declared top down: CodeWarrior emits .bss in reverse. */
u8 snd_drv_thread_stack[0x2000];
SndDrvRpcHandler snd_rpc_handlers[0x10];
u8 snd_rpc_saved[0x200];
sceSifQueueData snd_rpc_queue;
sceSifServeData snd_rpc_serve;
u8 snd_rpc_buf[0x200];
char snd_rpc_server_buf[0x200];
/* The IOP writes the reply here; volatile also keeps its address out of the copy loops. */
volatile s32 snd_rpc_reply[0x40];
s32 snd_drv_thread_started[2];
s32 snd_drv_bound;
s32 snd_drv_thread_id = -1;
const char snd_rpc_busy_msg[0x30] = "<CallRpcSyncWait> sceSifCheckStatRpc() == 1\n";

static s32 SndDrv_CallRpc(s32 target, s32 blocking, s32 ssize, s32 rsize, u32 cmd);
static void SndDrv_RpcServerThread(void);

/* Copies size bytes of src, when there is one, into the RPC buffer. */
static inline void SndDrv_CopyIn(u8 *dst, u8 *src, s32 size) {
    s32 i;

    if (src) {
        for (i = 0; i < size; i++) {
            dst[i] = src[i];
        }
    }
}

void SndDrv_RestoreState(void) {
    u8 *dst;
    s32 status, rpc_stat;
    s32 tries;

    dst = (u8 *)SND_RPC_PTR;
    tries = 10000000;
    goto check;
loop:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
check:
    rpc_stat = sceSifCheckStatRpc(&snd_rpc_client);
    status = 1;
    if (rpc_stat == status) {
        goto loop;
    }

out:
    if (status < 0) {
        return;
    }

    SndDrv_CopyIn(dst, snd_rpc_saved, 0x200);
    SndDrv_CallRpc(SND_TARGET_DRV, 1, 0x200, 0, SND_CMD_RESTORE_STATE);
}

void SndDrv_SaveState(void) {
    s32 status, rpc_stat;
    s32 tries;
    s32 i;

    tries = 10000000;
    goto check;
loop:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
check:
    rpc_stat = sceSifCheckStatRpc(&snd_rpc_client);
    status = 1;
    if (rpc_stat == status) {
        goto loop;
    }

out:
    if (status >= 0) {
        SndDrv_CallRpc(SND_TARGET_DRV, 1, 0, 0x200, SND_CMD_SAVE_STATE);
    }

    for (i = 0x1FF; i >= 0; i--) {
        snd_rpc_saved[i] = snd_rpc_buf[i];
    }
}

void SndDrv_SetParam(s32 param, s32 value) {
    SndDrv_CallArgs(SND_TARGET_DRV, 1, SND_CMD_SET_PARAM, (u16)param, (u16)value);
}

s32 SndDrv_AllocIopBuffer(s32 size) {
    s32 status, rpc_stat;
    s32 tries;
    s32 avail;
    s32 iop_addr = 0;

    tries = 10000000;
    goto check;
loop:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
check:
    rpc_stat = sceSifCheckStatRpc(&snd_rpc_client);
    status = 1;
    if (rpc_stat == status) {
        goto loop;
    }

out:
    if (status < 0) {
        avail = -1;
    } else {
        avail = SndDrv_CallRpc(SND_TARGET_DRV, 1, 0, 4, SND_CMD_ALLOC_BUFFER);
    }

    if (avail >= size) {
        iop_addr = sceSifAllocIopHeap(size);
    } else {
        tries = 10000000;
        goto check2;
loop2:
        if (tries < 0) {
            printf(snd_rpc_busy_msg);
            status = -1;
            goto out2;
        }

        tries--;
check2:
        rpc_stat = sceSifCheckStatRpc(&snd_rpc_client);
        status = 1;
        if (rpc_stat == status) {
            goto loop2;
        }

out2:
        if (status >= 0) {
            SndDrv_CallRpc(SND_TARGET_DRV, 1, 0, 4, SND_CMD_ALLOC_BUFFER);
        }
    }

    return iop_addr;
}

static inline s32 SndDrv_CreateThreadInline(void) {
    TP tp;
    s32 thread_id;

    tp.entry = SndDrv_RpcServerThread;
    tp.initPriority = 0x30;
    tp.stack = snd_drv_thread_stack;
    tp.stackSize = 0x2000;
    tp.gpReg = &_gp;
    thread_id = CreateThread((struct ThreadParam *)&tp);
    if (thread_id >= 0) {
        snd_drv_thread_id = thread_id;
        StartThread(thread_id, 0);

        return 1;
    }

    return 0;
}

s32 SndDrv_StartThread(void) {
    s32 status, rpc_stat;
    s32 tries;

    if (snd_drv_thread_started[0] == 0) {
        if (SndDrv_CreateThreadInline() != 0) {
            tries = 10000000;
            goto check;
loop:
            if (tries < 0) {
                printf(snd_rpc_busy_msg);
                status = -1;
                goto out;
            }

            tries--;
check:
            rpc_stat = sceSifCheckStatRpc(&snd_rpc_client);
            status = 1;
            if (rpc_stat == status) {
                goto loop;
            }

out:
            if (status >= 0) {
                SndDrv_CallRpc(SND_TARGET_DRV, 1, 0, 4, SND_CMD_START_THREAD);
            }

            snd_drv_thread_started[0] = 1;
        }

        return 1;
    }

    return 0;
}

void SndDrv_SetCallback(s32 index, SndDrvRpcHandler handler) {
    snd_rpc_handlers[index] = handler;
}

s32 *SndDrv_GetRecvBuffer(void) {
    return ((s32 *)snd_rpc_buf);
}

s32 SndDrv_CallWithData(s32 target, s32 blocking, s32 ssize, s32 rsize, s32 cmd, void *src) {
    u8 *dst = (u8 *)SND_RPC_PTR;
    s32 tries = 10000000;
    s32 status;
    s32 i;

    goto cond;
body:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
cond: {
    s32 t = sceSifCheckStatRpc(&snd_rpc_client);

    status = 1;
    if (t == 1) {
        goto body;
    }
}
out:
    if (status < 0) {
        return -1;
    }

    if (src != NULL) {
        for (i = 0; i < ssize; i++) {
            dst[i] = ((u8 *)src)[i];
        }
    }

    return SndDrv_CallRpc(target, blocking, ssize, rsize, cmd);
}

s32 SndDrv_Call1(s32 target, s32 blocking, s32 cmd, s32 arg) {
    s32 tries = 10000000;
    s32 status;

    goto cond;
body:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
cond: {
    s32 t = sceSifCheckStatRpc(&snd_rpc_client);

    status = 1;
    if (t == 1) {
        goto body;
    }
}
out:
    if (status < 0) {
        return -1;
    }

    *(s32 *)SND_RPC_PTR = arg;

    return SndDrv_CallRpc(target, blocking, 4, 4, cmd);
}

s32 SndDrv_Call(s32 target, s32 blocking, s32 cmd) {
    s32 status, rpc_stat;
    s32 tries;

    tries = 10000000;
    goto check;
loop:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
check:
    rpc_stat = sceSifCheckStatRpc(&snd_rpc_client);
    status = 1;
    if (rpc_stat == status) {
        goto loop;
    }

out:
    if (status < 0) {
        return -1;
    }

    return SndDrv_CallRpc(target, blocking, 0, 4, cmd);
}

#define va_start(ap, parm)                     \
    ((ap) = (char *)__builtin_next_arg(parm) - \
            ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, T) (*(T *)(((ap) += 8) - 8))

s32 SndDrv_CallArgs(s32 target, s32 blocking, s32 cmd, ...) {
    s32 tries;
    s32 *args;
    s32 status;
    va_list ap;

    args = (s32 *)SND_RPC_PTR;
    tries = 10000000;
    goto chk;
top:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
chk:
    if (sceSifCheckStatRpc(&snd_rpc_client) == 1) {
        goto top;
    }

    status = 1;
out:
    if (status < 0) {
        return -1;
    }

    va_start(ap, cmd);
    args[0] = va_arg(ap, s32);
    args[1] = va_arg(ap, s32);
    args[2] = va_arg(ap, s32);
    args[3] = va_arg(ap, s32);
    args[4] = va_arg(ap, s32);
    args[5] = va_arg(ap, s32);
    args[6] = va_arg(ap, s32);
    args[7] = va_arg(ap, s32);

    return SndDrv_CallRpc(target, blocking, 0x20, 4, cmd);
}

void SndDrv_SetPan(s32 id, u16 value_a, u16 value_b) {
    SndDrv_CallArgs(SND_TARGET_DRV, 1, SND_CMD_SET_PAN, id, value_a, value_b);
}

s32 SndDrv_IsInitialized(void) {
    return snd_drv_bound;
}

s32 SndDrv_Shutdown(void) {
    if ((snd_drv_bound != 0) && (snd_drv_thread_started[0] != 0)) {
        TerminateThread(snd_drv_thread_id);
        DeleteThread(snd_drv_thread_id);
        sceSifRemoveRpc(&snd_rpc_serve, &snd_rpc_queue);
        sceSifRemoveRpcQueue(&snd_rpc_queue);
    }

    snd_drv_bound = 0;
    snd_drv_thread_started[0] = 0;

    return 1;
}

s32 SndDrv_Bind(void) {
    s32 tries;
    s32 status;

    if (snd_drv_bound == 1) {
        return 0;
    }

    snd_drv_thread_started[0] = 0;
    do {
        sceSifBindRpc(&snd_rpc_client, 0x101A, 0);
    } while (snd_rpc_client.serve == 0);

    tries = 10000000;
    goto cond;
body:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto done;
    }

    tries--;
cond:
    if (sceSifCheckStatRpc(&snd_rpc_client) == 1) {
        goto body;
    }

    status = 1;
done:
    if (status >= 0) {
        SndDrv_CallRpc(SND_TARGET_DRV, 1, 0, 4, SND_CMD_BIND);
    }

    snd_drv_bound = 1;

    return 1;
}

static s32 SndDrv_CallRpc(s32 target, s32 blocking, s32 ssize, s32 rsize, u32 cmd) {
    s32 mode;
    s32 *buf;
    s32 tries;
    s32 status;

    mode = !(blocking != 0);
    buf = ((s32 *)snd_rpc_buf);
    ssize = (ssize + 0xF) & ~0xF;
    if (ssize > 0x200) {
        ssize = 0x200;
    }

    rsize = (rsize + 0xF) & ~0xF;
    if (rsize > 0x200) {
        rsize = 0x200;
    }

    tries = 10000000;
    goto cond;
body:
    if (tries < 0) {
        printf(snd_rpc_busy_msg);
        status = -1;
        goto out;
    }

    tries--;
cond: {
    s32 t = sceSifCheckStatRpc(&snd_rpc_client);

    status = 1;
    if (t == 1) {
        goto body;
    }
}
out:
    if (status < 0) {
        return -1;
    }

    sceSifCallRpc(&snd_rpc_client, ((target << 28) & 0xF0000000) | (cmd & 0x0FFFFFFF), mode, buf,
            ssize, buf, rsize, 0, 0);

    return buf[0];
}

/* snd_rpc_reply is volatile to keep its address out of the copy loop's registers. */

static inline void SndDrv_CopyBytes(void *dst, void *src, s32 size) {
    s32 i;

    for (i = 0; i < size; i++) {
        ((s8 *)dst)[i] = ((s8 *)src)[i];
    }
}

static void *SndDrv_RpcServerFunc(s32 fno, void *data, s32 size) {
    u32 handler = ((u32)fno & 0xF0000000) >> 28;
    s32 reply_size;
    void *reply;

    snd_rpc_reply[0] = 0;
    if (handler != 0 && snd_rpc_handlers[handler] != 0) {
        reply_size = 0;
        reply = snd_rpc_handlers[handler]((u32)fno & 0x0FFFFFFF, data, size, &reply_size);
        SndDrv_CopyBytes((void *)snd_rpc_reply, reply, reply_size);
    }

    return (void *)snd_rpc_reply;
}

static void SndDrv_RpcServerThread(void) {
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&snd_rpc_queue, GetThreadId());
    sceSifRegisterRpc(&snd_rpc_serve, 0x102A, SndDrv_RpcServerFunc, snd_rpc_server_buf, NULL, NULL,
            &snd_rpc_queue);
    sceSifRpcLoop(&snd_rpc_queue);
}

s32 Strm_DrvGetStatus(void) {
    return SndDrv_Call(SND_TARGET_STRM, 1, STRM_CMD_GET_STATUS);
}

void Strm_DrvCloseFile(s32 ch) {
    SndDrv_Call1(SND_TARGET_STRM, 1, STRM_CMD_CLOSE_FILE, ch);
}

void Strm_DrvStop(s32 ch) {
    SndDrv_Call1(SND_TARGET_STRM, 1, STRM_CMD_STOP, ch);
}

void Strm_DrvSetVolume(s32 ch, u16 volume0, u16 volume1) {
    SndDrv_CallArgs(SND_TARGET_STRM, 1, STRM_CMD_SET_VOLUME, ch, volume0, volume1);
}

s32 Strm_DrvSetMode(s32 ch, s32 loop) {
    return SndDrv_CallArgs(SND_TARGET_STRM, 1, STRM_CMD_SET_MODE, ch, loop);
}

s32 Strm_DrvOpen(s32 ch, s32 lsn, s32 buf_size) {
    return SndDrv_CallArgs(SND_TARGET_STRM, 1, STRM_CMD_OPEN, ch, lsn, buf_size) != 0;
}

s32 Strm_DrvOpenFile(s32 ch, void *name, s32 buf_size) {
    s32 len = strlen(name);

    if (!SndDrv_CallArgs(SND_TARGET_STRM, 1, STRM_CMD_OPEN_FILE, ch, buf_size)) {
        SndDrv_CallArgs(SND_TARGET_STRM, 1, STRM_CMD_CLOSE_FILE, ch);

        return 0;
    }

    if (!SndDrv_CallWithData(SND_TARGET_STRM, 1, len + 1, 0, ch | STRM_CMD_OPEN_NAME, name)) {
        SndDrv_Call1(SND_TARGET_STRM, 1, STRM_CMD_CLOSE_FILE, ch);

        return 0;
    }

    return 1;
}

void Strm_DrvClose(void) {
    if (strm_drv_active != 0) {
        SndDrv_Call(SND_TARGET_STRM, 1, STRM_CMD_CLOSE);
        strm_drv_active = 0;
    }
}

void Strm_DrvInit(void) {
    if (strm_drv_active != 1) {
        SndDrv_Call(SND_TARGET_STRM, 1, STRM_CMD_INIT);
        strm_drv_active = 1;
    }
}

s32 SndDrv_FlushEffects(void) {
    FlushCache(0);
    snd_effect_volume = 0x3FFF;
    {
        s32 volume = snd_effect_volume;

        SndDrv_CallArgs(SND_TARGET_STRM, 1, STRM_CMD_EFFECT_VOLUME, volume, volume);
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
    SndDrv_CallArgs(SND_TARGET_BGM, 1, BGM_CMD_SET_REVERB, a, b, c);
}

void SndDrv_AllocBuffer(void) {
    if (bgm_dma_alloc != 0) {
        return;
    }

    bgm_dma_alloc = (sptr)malloc(0x8040);
    bgm_dma_buf = (u8 *)((bgm_dma_alloc + 0x3F) & ~0x3F);
    bgm_state.unk_00 = 0x40000;
    bgm_state.unk_10 = 0x8000;
    bgm_state.unk_14 = 0x2000;
    bgm_dma_buf_size = 0x8000;
}
