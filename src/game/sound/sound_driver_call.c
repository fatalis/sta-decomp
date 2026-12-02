#include "game/sound.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"

typedef ThreadParam TP;
typedef char *va_list;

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

const char snd_rpc_busy_msg[0x30] = { 0x3c, 0x43, 0x61, 0x6c, 0x6c, 0x52, 0x70, 0x63, 0x53, 0x79,
    0x6e, 0x63, 0x57, 0x61, 0x69, 0x74, 0x3e, 0x20, 0x73, 0x63, 0x65, 0x53, 0x69, 0x66, 0x43, 0x68,
    0x65, 0x63, 0x6b, 0x53, 0x74, 0x61, 0x74, 0x52, 0x70, 0x63, 0x28, 0x29, 0x20, 0x3d, 0x3d, 0x20,
    0x31, 0xa, 0, 0, 0, 0 };

static s32 SndDrv_CallRpc(s32 target, s32 blocking, s32 ssize, s32 rsize, u32 cmd);
static void SndDrv_RpcServerThread(void);

void SndDrv_RestoreState(void) {
    u8 *dst;
    s32 status, rpc_stat;
    s32 tries;
    s32 i;

    dst = (u8 *)(((u32)snd_rpc_buf & 0x0FFFFFFF) | 0x20000000);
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
    if (snd_rpc_saved) {
        for (i = 0; i < 0x200; i++) {
            dst[i] = snd_rpc_saved[i];
        }
    }
    SndDrv_CallRpc(0, 1, 0x200, 0, 0x80000);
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
        SndDrv_CallRpc(0, 1, 0, 0x200, 0x70000);
    }
    for (i = 0x1FF; i >= 0; i--) {
        snd_rpc_saved[i] = snd_rpc_buf[i];
    }
}

void SndDrv_SetParam(s32 param, s32 value) {
    SndDrv_CallArgs(0, 1, 0x60000, (u16)param, (u16)value);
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
        avail = SndDrv_CallRpc(0, 1, 0, 4, 0x30000);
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
            SndDrv_CallRpc(0, 1, 0, 4, 0x30000);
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
    thread_id = CreateThread(&tp);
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
                SndDrv_CallRpc(0, 1, 0, 4, 0x20000);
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
    u8 *dst = (u8 *)(((u32)snd_rpc_buf & 0x0FFFFFFF) | 0x20000000);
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
    *(s32 *)(((u32)snd_rpc_buf & 0x0FFFFFFF) | 0x20000000) = arg;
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

    args = (s32 *)(((u32)snd_rpc_buf & 0x0FFFFFFF) | 0x20000000);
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
    SndDrv_CallArgs(0, 1, 0x40000, id, value_a, value_b);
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
        SndDrv_CallRpc(0, 1, 0, 4, 0x10000);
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
