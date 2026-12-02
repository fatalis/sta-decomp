#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

s32 SndBank_IopTransferB(StamBlock *block, u32 group) {
    s32 step;
    s32 result;
    u32 size;
    s8 *data;

    result = -1;
    switch (snd_upload.state) {
    case 0:
        if (group >= 4 || snd_state.bank[group] == -1) {
            break;
        }
        snd_upload.remaining = block->size;
        snd_upload.state = 1;
        snd_upload.offset = 0;
        snd_upload.size = 0;
    case 1:
        data = (s8 *)Stam_GetData(block) + snd_upload.offset;
        snd_upload.size = (snd_upload.remaining > 0x40000) ? 0x40000 : snd_upload.remaining;
        Se_SetBankSlot(snd_state.bank[group], snd_state.spu_addr[group] + snd_upload.offset);
        if (snd_upload.size > 0x1000) {
            FlushCache(0);
            Dma_SprCopy(snd_upload_buf, data, ((snd_upload.size + 0xF) & ~0xF) >> 4);
        } else {
            memcpy(snd_upload_buf, data, snd_upload.size);
        }
        FlushCache(0);
        result = 0;
        snd_upload.state = 2;
        break;
    case 2:
        step = Se_TransferBank(snd_state.bank[group], snd_upload_buf, snd_upload.size);
        if (step == 1) {
            snd_upload.state = 3;
            goto three;
        }
        if (step == 0) {
            result = 0;
            break;
        }
        snd_upload.state = 0;
        break;
    case 3:
three:
        snd_upload.remaining = snd_upload.remaining - (size = snd_upload.size);
        snd_upload.offset += size;
        if (snd_upload.remaining != 0) {
            result = 0;
            snd_upload.state = 1;
        } else {
            snd_upload.state = 0;
            result = 1;
            Se_SetBankSlot(snd_state.bank[group], snd_state.spu_addr[group]);
        }
        break;
    default:
        snd_upload.state = 0;
        break;
    }
    FlushCache(0);
    return result;
}
