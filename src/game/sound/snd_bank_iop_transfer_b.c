#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

s32 Se_TransferBank(s8, s32 *, u32);

s32 SndBank_IopTransferB(StamBlock *arg0, u32 arg1) {
    s32 r;
    s32 ret;
    u32 n;
    s8 *p;

    ret = -1;
    switch (snd_upload_0022F080.state) {
    case 0:
        if (arg1 >= 4 || snd_state_0022EBC0.bank[arg1] == -1) {
            break;
        }
        snd_upload_0022F080.remaining = arg0->size;
        snd_upload_0022F080.state = 1;
        snd_upload_0022F080.offset = 0;
        snd_upload_0022F080.size = 0;
    case 1:
        p = (s8 *)Stam_GetData(arg0) + snd_upload_0022F080.offset;
        snd_upload_0022F080.size =
                (snd_upload_0022F080.remaining > 0x40000) ? 0x40000 : snd_upload_0022F080.remaining;
        Se_SetBankSlot(snd_state_0022EBC0.bank[arg1],
                snd_state_0022EBC0.spu_addr[arg1] + snd_upload_0022F080.offset);
        if (snd_upload_0022F080.size > 0x1000) {
            FlushCache(0);
            Dma_SprCopy(snd_upload_buf_0022F090, p, ((snd_upload_0022F080.size + 0xF) & ~0xF) >> 4);
        } else {
            memcpy(snd_upload_buf_0022F090, p, snd_upload_0022F080.size);
        }
        FlushCache(0);
        ret = 0;
        snd_upload_0022F080.state = 2;
        break;
    case 2:
        r = Se_TransferBank(
                snd_state_0022EBC0.bank[arg1], snd_upload_buf_0022F090, snd_upload_0022F080.size);
        if (r == 1) {
            snd_upload_0022F080.state = 3;
            goto three;
        }
        if (r == 0) {
            ret = 0;
            break;
        }
        snd_upload_0022F080.state = 0;
        break;
    case 3:
three:
        snd_upload_0022F080.remaining =
                snd_upload_0022F080.remaining - (n = snd_upload_0022F080.size);
        snd_upload_0022F080.offset += n;
        if (snd_upload_0022F080.remaining != 0) {
            ret = 0;
            snd_upload_0022F080.state = 1;
        } else {
            snd_upload_0022F080.state = 0;
            ret = 1;
            Se_SetBankSlot(snd_state_0022EBC0.bank[arg1], snd_state_0022EBC0.spu_addr[arg1]);
        }
        break;
    default:
        snd_upload_0022F080.state = 0;
        break;
    }
    FlushCache(0);
    return ret;
}
