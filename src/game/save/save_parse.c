#include "game/save.h"
#include "game/core.h"
#include "sdk/string.h"
#include "game/player.h"

void Save_ParseOptions(s32 chunk_in) {
    SaveChunk *chunk = (SaveChunk *)chunk_in;
    s32 *size;
    u8 *data;
    const s8 *end1 = &save_tag_end[1];
    const s8 *end2 = &save_tag_end[2];
    const s8 *end3 = &save_tag_end[3];

    while (1) {
        size = (s32 *)&chunk->copy_size;
        data = (u8 *)(size + 4);
        data += (chunk->unk_1C + 15) & ~15;
        if (chunk->tag == (save_tag_end[0] | (*end1 << 8) | (*end2 << 16) | (*end3 << 24))) {
            return;
        }
        switch (chunk->tag) {
        case 0x6154504F:
            memcpy(&option_data->options, data, *size);
            break;
        case 0x61535953:
            memcpy(option_data->slots, data, *size);
            break;
        }
        chunk = (SaveChunk *)((u8 *)chunk + chunk->size);
    }
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void SaveChunk_Init(
        SaveChunk *chunk, const s8 *tag, u32 size, u32 copy_size, u32 data_size) {
    chunk->tag = FCC(tag);
    chunk->size = size;
    chunk->unk_8 = 0x43;
    chunk->unk_8_8 = 0;
    chunk->unk_C = 1;
    chunk->unk_E = 0;
    chunk->copy_size = copy_size;
    chunk->data_size = data_size;
    chunk->unk_18 = 0;
    chunk->unk_1C = 0;
}

void Save_WriteOptions(void) {
    SaveOptions *opts = option_data;

    SaveChunk_Init(&opts->options_chunk, save_tag_options, 0x30, 0x20, 0x10);
    opts = option_data;
    SaveChunk_Init(&opts->system_chunk, save_tag_system, 0xA0, 0x90, 0x80);
    opts = option_data;
    SaveChunk_Init(&opts->end_chunk, save_tag_end, 0x20, 0x10, 0);
}

void Save_ApplyLoaded(void) {
    Vec pos;
    Vec rot;

    pos.x = save_data->player.pos[0];
    pos.y = save_data->player.pos[1];
    pos.z = save_data->player.pos[2];
    pos.w = 0.0f;
    rot.x = 0.00024414062f * save_data->player.rot[0];
    rot.y = 0.00024414062f * save_data->player.rot[1];
    rot.w = 0.0f;
    rot.z = 0.0f;
    if (save_data->player.summary.new_game_plus != 1) {
        Player_SetStartPos(&pos, &rot);
    }
    PlayerData_Load(&save_data->player);
    PlayTime_Load(&save_data->player.play_time);
    PlayTime_Tick();
}

void Save_ParseGameImage(s32 chunk_in) {
    SaveChunk *chunk = (SaveChunk *)chunk_in;
    s32 *size;
    u8 *data;
    const s8 *end1 = &save_tag_end[1];
    const s8 *end2 = &save_tag_end[2];
    const s8 *end3 = &save_tag_end[3];

    while (1) {
        size = (s32 *)&chunk->copy_size;
        data = (u8 *)(size + 4);
        data += (chunk->unk_1C + 15) & ~15;
        if (chunk->tag == (save_tag_end[0] | (*end1 << 8) | (*end2 << 16) | (*end3 << 24))) {
            return;
        }
        switch (chunk->tag) {
        case 0x61534350:
            memcpy(&save_data->player, data, *size);
            break;
        case 0x6150414D:
            memcpy(&save_data->map, data, *size);
            break;
        case 0x61454E45:
            memcpy(save_data->bestiary, data, *size);
            break;
        case 0x614D5449:
            memcpy(save_data->item_bits, data, *size);
            break;
        case 0x61484353:
            memcpy(save_data->stock, data, *size);
            break;
        }
        chunk = (SaveChunk *)((u8 *)chunk + chunk->size);
    }
}

void Save_StoreGame(void) {
    PlayerData *pd;
    SaveData *save;

    pd = PlayerData_Get();
    PlayTime_CopyClock(&pd->play_time);
    pd->summary.time_h = pd->play_time.hour;
    pd->summary.time_m = pd->play_time.minute;
    pd->summary.time_s = pd->play_time.second;
    memcpy(&save_data->player, pd, sizeof(PlayerData));
    save = save_data;
    SaveChunk_Init(&save->player_chunk, save_tag_player, 0x10C0, 0x10B0, 0x10A0);
    save = save_data;
    SaveChunk_Init(&save->map_chunk, save_tag_map, 0x49E0, 0x49D0, 0x49C0);
    save = save_data;
    SaveChunk_Init(&save->enemy_chunk, save_tag_enemy, 0xA0, 0x90, 0x80);
    save = save_data;
    SaveChunk_Init(&save->item_chunk, save_tag_item, 0xA0, 0x90, 0x80);
    save = save_data;
    SaveChunk_Init(&save->stock_chunk, save_tag_stock, 0x2020, 0x2010, 0x2000);
    save = save_data;
    SaveChunk_Init(&save->end_chunk, save_tag_end, 0x20, 0x10, 0);
}

SaveData *Save_GetData(void) {
    return save_data;
}

const s8 save_tag_end[8] = "END_";
const s8 save_tag_options[8] = "OPTa";
const s8 save_tag_system[0x8] = "SYSa";
