#include "game/ee.h"
#include "game/save.h"
#include "sdk/string.h"

s32 save_poll_port;
s32 save_port;
s32 save_mc_slot;
s32 save_request;

s32 SaveSys_Update(void) {
    s32 result;

    if (save_step < 0) {
        save_step = 0;
        save_request = 1;
    }
    result = Mc_Update();
    if (0 < result) {
        return 0;
    }
    switch (save_request) {
    case 0:
        break;
    case 1:
        SaveSys_StepPollCards(result);
        break;
    case 2:
        SaveSys_StepScan(result);
        break;
    case 5:
        SaveSys_StepSave(result);
        break;
    case 6:
        SaveSys_StepLoad(result);
        break;
    case 3:
        SaveSys_StepFormat(result);
        break;
    case 4:
        SaveSys_StepUnformat(result);
        break;
    }
    return 0;
}

s32 SaveSys_Init(s32 port, s32 slot, sceMcIconSys *icon_sys, s8 *icon_file, s32 icon_size) {
    s32 i;
    s32 *dst;
    s32 n;
    s32 *src;
    SaveCard *card;

    src = (s32 *)(icon_sys);
    if (save_sys_ready != 0) {
        return -1;
    }
    if (Mc_Init() != 0) {
        return -1;
    }
    save_port = port;
    save_mc_slot = slot;
    save_poll_port = 0;
    save_io_buf = 0;
    save_file_no = 0;
    memset(save_dir_probe, 0, 0x206);
    save_icon_file = icon_file;
    dst = (s32 *)(save_icon_sys);
    save_icon_size = icon_size;
    n = 0xF1;
    save_io_size = 0;
    do {
        n -= 1;
        *dst = *src;
        src = (s32 *)((u8 *)src + 4);
        dst = (s32 *)((u8 *)dst + 4);
    } while (n > 0);
    i = 0;
    card = save_cards;
    do {
        card->info_valid = 0;
        card->present = 0;
        i += 1;
        card->formatted = 0;
        card->dir_exists = 0;
        card->dir_valid = 0;
        card->free_clusters = 0;
        card->request = 0;
        card->status = 0;
        card->dir_count = 0;
        card->files = 0;
        card->empty_files = 0;
        card++;
    } while (i < 2);
    save_step = 0;
    save_request = 1;
    save_sys_ready = 1;
    return 0;
}
