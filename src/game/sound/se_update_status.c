#include "game/sound.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
u8 se_cmd_queue[0x200];
SeDriverStatus se_driver_status;
u32 se_voice_status[0x10];
s32 se_cmd_reply_size = 1;

void Se_FlushQueue(void) {
    s32 n = se_cmd_ptr - se_cmd_queue;

    if (n > 1) {
        SndDrv_CallWithData(4, 1, n, se_cmd_reply_size, 0x1100, se_cmd_queue);
        Se_ParseVoiceMap((u8 *)SndDrv_GetRecvBuffer());
    }
    se_cmd_queue[0] = 0;
    se_cmd_ptr = se_cmd_queue + 1;
    se_cmd_reply_size = 1;
}

void Se_SetSpuBase(s32 addr) {
    se_spu_heap.next = addr;
    se_spu_heap.start = addr;
}

void Se_SetMasterVolume(s32 volume) {
    SndDrv_Call1(4, 1, 0x400, volume & 0xFFFF);
}

void Se_StopGroup(s32 group) {
    SndDrv_Call1(4, 1, 0x10300, group);
}

s32 Se_GetFlag(void) {
    return se_driver_status.unk_04;
}

s32 Se_ReadStatus(void) {
    s32 result;
    u8 *src;
    s32 i;
    u8 *dst;

    result = SndDrv_CallWithData(4, 1, 0, 0xA0, 0x810200, NULL);
    src = (u8 *)(s32)SndDrv_GetRecvBuffer();
    dst = (u8 *)&se_driver_status;
    for (i = 0; i < 0xA0; i++) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }
    return result;
}

/* The driver's reply: eight status words, one bit per sounding voice. */
#define SE_STATUS_SIZE (8 * sizeof(u32))

void Se_UpdateStatus(void) {
    s32 *reply;
    s32 bit;
    s32 i;
    s8 voice;
    SeVoice *entry;

    reply = SndDrv_GetRecvBuffer();
    SndDrv_CallWithData(4, 1, 0, 0x20, 0x20700, NULL);
    /* One counter for all three loops: a copy helper with its own changes the registers. */
    for (i = 0; i < SE_STATUS_SIZE; i++) {
        ((u8 *)se_voice_status)[i] = ((u8 *)reply)[i];
    }
    for (i = 0; i < 8; i++) {
        for (bit = 0; bit < 32; bit++) {
            voice = se_state.voice_map[i][bit];
            if (!(0 > voice) && voice < 0x40) {
                if (se_state.voices[voice].state == 1 &&
                        !((1 << bit) & se_voice_status[se_state.ports[i].channel])) {
                    se_state.voices[voice].state = -1;
                    se_state.voice_map[i][bit] = -1;
                }
            }
        }
    }
    for (i = 0; i < 0x40; i++) {
        entry = &se_state.voices[i];
        if (entry->state == 1 &&
                !((1 << entry->bit) & se_voice_status[se_state.ports[entry->port].channel])) {
            entry->state = -1;
        }
    }
}
