#include "game/core.h"
#include "game/map_object.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"

const char map_se_path_fmt[0x10] = "se/m%3.03ds.mse\000";
MapSeLoad map_se_load_state;

static void MapSe_LoadTask(void) {
    s8 path[256];
    s32 rest;
    s32 qwords;
    s32 size;
    s32 chunk;
    FileHandle *file;
    s32 bulk;

    if (map_area_pool == 0) {
        return;
    }
    if (map_area_pool->planned && map_area_pool->dead_count != 0) {
        return;
    }
    if (map_se_load_state.request != -1) {
        if (map_se_load_state.task != 0) {
            if ((u8)Res_GetState(map_se_load_state.task)) {
                Task_AddWrap(map_se_load_state.task);
            } else {
                Task_RunWrap(map_se_load_state.task);
                map_se_load_state.task = 0;
            }
        }
        if (map_se_load_state.task == 0) {
            map_se_load_state.ready = 0;
            map_se_load_state.id = map_se_load_state.request;
            map_se_load_state.request = -1;
            sprintf(path, map_se_path_fmt, map_se_load_state.id / 10);
            file = Arc_FindByHash(File_HashName(path));
            size = File_GetBufSize(file);
            File_Close(file);
            map_se_load_state.size = size;
            map_se_load_state.copied = 0;
            map_se_load_state.task = Res_StartRead(path, 0x101, load_buf);
            if (map_se_load_state.task == 0) {
                if (map_se_load_state.task != 0) {
                    Task_AddWrap(map_se_load_state.task);
                    map_se_load_state.task = 0;
                }
                map_se_load_state.forced = 0;
                map_se_load_state.task = 0;
                map_se_load_state.id = -1;
                map_se_load_state.request = -1;
                map_se_load_state.ready = 0;
                return;
            }
            Task_FlushWrap(map_se_load_state.task, 0);
        }
    } else if (map_se_load_state.id != -1) {
        switch ((u8)Res_GetState(map_se_load_state.task)) {
        case 0:
            break;
        case 5:
            chunk = map_se_load_state.size - map_se_load_state.copied;
            chunk = umin(chunk, 0x80000);
            qwords = chunk >> 4;
            bulk = qwords << 4;
            rest = chunk - bulk;
            FlushCache(0);
            Dma_SprCopy(mem_regions.base[1] + map_se_load_state.copied, load_buf, qwords);
            if (rest > 0) {
                memcpy(mem_regions.base[1] + bulk, (s32 *)(load_buf + bulk), rest);
            }
            map_se_load_state.copied += chunk;
            Task_RemoveWrap(map_se_load_state.task);
            break;
        case 1:
        case 2:
        case 4:
            break;
        case 3:
        case 6:
            if (map_se_load_state.ready == 0) {
                MapSe_BindBank((StamChunk *)mem_regions.base[1], (s32)mem_regions.base[1]);
                Snd_SetBankArea(map_se_load_state.id);
                Snd_RequestMapSeBank(map_se_load_state.id);
                map_se_load_state.ready = 1;
            }
            break;
        }
    }
}

void MapSe_Flush(void) {
    if (map_se_load_state.task != 0) {
        Task_AddWrap(map_se_load_state.task);
        map_se_load_state.task = 0;
    }
    map_se_load_state.forced = 0;
    map_se_load_state.task = 0;
    map_se_load_state.id = -1;
    map_se_load_state.request = -1;
    map_se_load_state.ready = 0;
}

s32 MapSe_IsReady(void) {
    return map_se_load_state.ready;
}

void MapSe_Request(s32 area_id, s32 force) {
    if (map_se_load_state.id != area_id) {
        if (map_se_load_state.forced != 0) {
            if (force != 0) {
                goto block_4;
            }
        } else {
block_4:
            map_se_load_state.request = area_id;
            map_se_load_state.forced = force;
        }
    }
}

void MapSe_Init(void) {
    if (map_se_load_state.task != 0) {
        Task_AddWrap(map_se_load_state.task);
        map_se_load_state.task = 0;
    }
    map_se_load_state.forced = 0;
    map_se_load_state.task = 0;
    map_se_load_state.id = -1;
    map_se_load_state.request = -1;
    map_se_load_state.ready = 0;
    Task_Register(MapSe_LoadTask);
    memset(&map_se_load_state, 0, sizeof(MapSeLoad));
    map_se_load_state.id = -1;
    map_se_load_state.request = -1;
}
