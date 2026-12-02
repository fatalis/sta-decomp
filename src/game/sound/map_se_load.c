#include "game/core.h"
#include "game/map_object.h"
#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"

const char map_se_stream_rodata_001FE8A0[0x10] = "se/m%3.03ds.mse\000";
MapSeLoad map_se_load_bss_004BC2D0;

void MapSe_LoadTask(void) {
    s8 buf[256];
    s32 rem;
    s32 q;
    s32 sz;
    s32 n;
    FileHandle *h;
    s32 off;

    if (D_002022C4 == 0) {
        return;
    }
    if (D_002022C4->planned && D_002022C4->dead_count != 0) {
        return;
    }
    if (map_se_load_bss_004BC2D0.request != -1) {
        if (map_se_load_bss_004BC2D0.task != 0) {
            if ((u8)Res_GetState(map_se_load_bss_004BC2D0.task)) {
                Task_AddWrap(map_se_load_bss_004BC2D0.task);
            } else {
                Task_RunWrap(map_se_load_bss_004BC2D0.task);
                map_se_load_bss_004BC2D0.task = 0;
            }
        }
        if (map_se_load_bss_004BC2D0.task == 0) {
            map_se_load_bss_004BC2D0.ready = 0;
            map_se_load_bss_004BC2D0.id = map_se_load_bss_004BC2D0.request;
            map_se_load_bss_004BC2D0.request = -1;
            sprintf(buf, map_se_stream_rodata_001FE8A0, map_se_load_bss_004BC2D0.id / 10);
            h = Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
            sz = File_GetBufSize(h);
            File_Close(h);
            map_se_load_bss_004BC2D0.size = sz;
            map_se_load_bss_004BC2D0.copied = 0;
            map_se_load_bss_004BC2D0.task = Res_StartRead(buf, 0x101, load_buf_00270F40);
            if (map_se_load_bss_004BC2D0.task == 0) {
                if (map_se_load_bss_004BC2D0.task != 0) {
                    Task_AddWrap(map_se_load_bss_004BC2D0.task);
                    map_se_load_bss_004BC2D0.task = 0;
                }
                map_se_load_bss_004BC2D0.unk_08 = 0;
                map_se_load_bss_004BC2D0.task = 0;
                map_se_load_bss_004BC2D0.id = -1;
                map_se_load_bss_004BC2D0.request = -1;
                map_se_load_bss_004BC2D0.ready = 0;
                return;
            }
            Task_FlushWrap(map_se_load_bss_004BC2D0.task, 0);
        }
    } else if (map_se_load_bss_004BC2D0.id != -1) {
        switch ((u8)Res_GetState(map_se_load_bss_004BC2D0.task)) {
        case 0:
            break;
        case 5:
            n = map_se_load_bss_004BC2D0.size - map_se_load_bss_004BC2D0.copied;
            n = umin(n, 0x80000);
            q = n >> 4;
            off = q << 4;
            rem = n - off;
            FlushCache(0);
            Dma_SprCopy((void *)(*sound_bank_load_bss_00222B54 + map_se_load_bss_004BC2D0.copied),
                    load_buf_00270F40, q);
            if (rem > 0) {
                memcpy((void *)(*sound_bank_load_bss_00222B54 + off),
                        (s32 *)(load_buf_00270F40 + off), rem);
            }
            map_se_load_bss_004BC2D0.copied += n;
            Task_RemoveWrap(map_se_load_bss_004BC2D0.task);
            break;
        case 1:
        case 2:
        case 4:
            break;
        case 3:
        case 6:
            if (map_se_load_bss_004BC2D0.ready == 0) {
                MapSe_BindBank(
                        (void *)(*sound_bank_load_bss_00222B54), *sound_bank_load_bss_00222B54);
                Snd_SetStreamId(map_se_load_bss_004BC2D0.id);
                Snd_StartStream1(map_se_load_bss_004BC2D0.id);
                map_se_load_bss_004BC2D0.ready = 1;
            }
            break;
        }
    }
}

void MapSe_Flush(void) {
    if (map_se_load_bss_004BC2D0.task != 0) {
        Task_AddWrap(map_se_load_bss_004BC2D0.task);
        map_se_load_bss_004BC2D0.task = 0;
    }
    map_se_load_bss_004BC2D0.unk_08 = 0;
    map_se_load_bss_004BC2D0.task = 0;
    map_se_load_bss_004BC2D0.id = -1;
    map_se_load_bss_004BC2D0.request = -1;
    map_se_load_bss_004BC2D0.ready = 0;
}

s32 MapSe_GetState(void) {
    return map_se_load_bss_004BC2D0.ready;
}

void MapSe_Request(s32 arg0, s32 arg1) {
    if (map_se_load_bss_004BC2D0.id != arg0) {
        if (map_se_load_bss_004BC2D0.unk_08 != 0) {
            if (arg1 != 0) {
                goto block_4;
            }
        } else {
block_4:
            map_se_load_bss_004BC2D0.request = arg0;
            map_se_load_bss_004BC2D0.unk_08 = arg1;
        }
    }
}

void MapSe_Init(void) {
    if (map_se_load_bss_004BC2D0.task != 0) {
        Task_AddWrap(map_se_load_bss_004BC2D0.task);
        map_se_load_bss_004BC2D0.task = 0;
    }
    map_se_load_bss_004BC2D0.unk_08 = 0;
    map_se_load_bss_004BC2D0.task = 0;
    map_se_load_bss_004BC2D0.id = -1;
    map_se_load_bss_004BC2D0.request = -1;
    map_se_load_bss_004BC2D0.ready = 0;
    Task_Register(MapSe_LoadTask);
    memset(&map_se_load_bss_004BC2D0, 0, sizeof(MapSeLoad));
    map_se_load_bss_004BC2D0.id = -1;
    map_se_load_bss_004BC2D0.request = -1;
}
