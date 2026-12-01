#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

s32 SndBank_LoadStep(StamBlock *a0, u32 idx) {
    StamBlock *s3;
    StamBlock *s2;
    s32 ret;
    s32 r;
    SndBankLoad *s0;
    s32 x0, x1, x2;

    s0 = &snd_bank_load_0022F040[idx];
    s3 = (StamBlock *)((u8 *)a0 + a0->next);
    s2 = (StamBlock *)((u8 *)s3 + s3->next);
    x0 = a0->size;
    x1 = s3->size;
    x2 = s2->size;
    if (x0 == 0 || x1 == 0 || x2 == 0) {
        return -1;
    }
    ret = -1;
    switch (s0->state) {
    case 0:
        r = SndBank_IopTransferC(a0, idx);
        if (r == 1) {
            s0->state = 1;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            break;
        }
    case 1:
        r = SndBank_IopTransferB(s3, idx);
        if (r == 1) {
            s0->state = 2;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            break;
        }
    case 2:
        if (Se_SetChannel(idx, snd_state_0022EBC0.bank[idx], 0) == -1) {
            break;
        }
        s0->state = 3;
    case 3:
        r = SndBank_IopTransferA(s2, idx);
        if (r == 1) {
            s0->state = 4;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            break;
        }
    case 4:
        if (Se_BindBank(snd_state_0022EBC0.port[idx], snd_state_0022EBC0.bank[idx]) == -1) {
            break;
        }
        s0->state = 5;
    case 5:
        s0->state = 0;
        ret = 1;
        break;
    default:
        s0->state = 0;
        break;
    }
    return ret;
}

s32 SndBank_IopTransferA(StamBlock *arg0, u32 arg1) {
    s32 ret;
    s32 r;
    s8 *q;

    ret = -1;
    switch (snd_upload_0022F080.state) {
    case 0:
        if (arg1 >= 4) {
            break;
        }
        snd_state_0022EBC0.port[arg1] = Se_FindFreeBank();
        if (snd_state_0022EBC0.port[arg1] == -1) {
            break;
        }
        if ((u32)arg0->size > 0x40000) {
            break;
        }
        snd_upload_0022F080.remaining = arg0->size;
        snd_upload_0022F080.state = 1;
        snd_upload_0022F080.offset = 0;
        snd_upload_0022F080.size = 0;
    case 1:
        q = (s8 *)Stam_GetData(arg0);
        snd_upload_0022F080.size = snd_upload_0022F080.remaining;
        memcpy(snd_upload_buf_0022F090, q, snd_upload_0022F080.size);
        FlushCache(0);
        snd_upload_0022F080.state = 2;
    case 2:
        r = Se_UploadBank(
                snd_state_0022EBC0.port[arg1], snd_upload_buf_0022F090, snd_upload_0022F080.size);
        if (r == 1) {
            snd_upload_0022F080.state = 3;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            snd_upload_0022F080.state = 0;
            break;
        }
    case 3:
        snd_upload_0022F080.state = 0;
        ret = 1;
        break;
    default:
        snd_upload_0022F080.state = 0;
        break;
    }
    FlushCache(0);
    return ret;
}
