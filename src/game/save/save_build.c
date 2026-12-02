#include "game/player.h"
#include "sdk/string.h"
#include "game/save.h"

SaveData save_image;

void Player_SetNewGamePlus(s32 value) {
    PlayerData *pd;

    pd = PlayerData_Get();
    if (pd != NULL) {
        pd->summary.new_game_plus = value;
    }

    save_data->player.summary.new_game_plus = value;
}

s32 Save_GetNewGamePlus(void) {
    return save_data->player.summary.new_game_plus;
}

u8 Save_GetLocation(void) {
    return save_data->player.summary.location;
}

static inline StockEntry *Inventory_GetSlotInline(s16 item_id) {
    StockEntry *entry;

    if (0 > item_id || item_id >= 0x400) {
        entry = NULL;
    } else {
        entry = &save_data->stock[item_id];
    }

    return entry;
}

void Save_InitNewGamePlus(void) {
    PlayerData *pd;
    s32 i;

    pd = PlayerData_Get();
    for (i = 0; i < 0x2A; i++) {
        memset(save_map->states[i].flags, 0, sizeof(save_map->states[i].flags));
        memset(save_map->states[i].kills, 0, sizeof(save_map->states[i].kills));
        memset(save_map->states[i].bits, 0, sizeof(save_map->states[i].bits));
        memset(&save_map->states[i].items, 0, sizeof(save_map->states[i].items));
        memset(save_map->states[i].fields, 0, sizeof(save_map->states[i].fields));
    }

    memset(save_map->area_kills, 0, sizeof(save_map->area_kills));
    save_data->player.summary.new_game_plus = 1;
    save_data->player.summary.location = 10;
    for (i = 0x1F; i <= 0x31; i++) {
        memset(&pd->inventory[i], 0, sizeof(pd->inventory[i]));
        memset(Inventory_GetSlotInline(i), 0, sizeof(StockEntry));
    }

    for (i = 3; i <= 0xB; i++) {
        if ((u32)(i - 4) > 1) {
            Inventory_AddItem(i, 10);
        }
    }

    Inventory_AddItem(0x14, 5);
    Inventory_AddItem(0x15, 0x14);
    Inventory_AddItem(0x16, 5);
    Inventory_AddItem(0x17, 0x1E);
    for (i = 0x3D; i <= 0x45; i++) {
        if (i == 0x42 || i == 0x43) {
            Inventory_AddItem(i, 0x28);
        } else {
            Inventory_AddItem(i, 5);
        }
    }

    Inventory_AddItem(0x6A, 1);
    Inventory_AddItem(0x7B, 1);
    Inventory_AddItem(0xE0, 1);
    Inventory_AddItem(0xED, 1);
    Inventory_AddItem(0xF5, 1);
    Inventory_AddItem(0x133, 1);
    Inventory_AddItem(0x148, 1);
    Inventory_AddItem(0x151, 1);
    Inventory_AddItem(0x1A1, 1);
    Inventory_AddItem(0x1FA, 1);
    Inventory_AddItem(0x25B, 1);
    Inventory_AddItem(0x25D, 1);
    Inventory_AddItem(0x2D6, 1);
    Inventory_AddItem(0x2DF, 1);
    Inventory_AddItem(0x2FF, 1);
    Inventory_AddItem(0x300, 1);
    Inventory_AddItem(0x323, 1);
    Inventory_AddItem(0x32F, 1);
    Inventory_AddItem(0x331, 1);
    Inventory_AddItem(0x33F, 1);
    Inventory_AddItem(0x347, 1);
    Inventory_AddItem(0x355, 1);
    Inventory_AddItem(0x369, 1);
    Inventory_AddItem(0x392, 1);
    Inventory_AddItem(0x397, 1);
    Inventory_AddItem(0x39C, 1);
    Inventory_AddItem(0x3A9, 1);
    Inventory_AddItem(0x3C6, 1);
    Inventory_AddItem(0x3CC, 1);
    pd->summary.new_game_plus = 1;
    pd->summary.location = 10;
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

void Save_BuildGame(SaveData *save) {
    s32 i;
    s32 j;

    memset(save, 0, sizeof(SaveData));
    for (i = 0; i < 0x2A; i++) {
        for (j = 0; j < 16; j++) {
            save->map.states[i].items.ids[j] = -1;
        }
    }

    save->player.summary.location = 0xFF;
    Inventory_AddItem(0x3, 1);
    Inventory_AddItem(0x4, 7);
    Inventory_AddItem(0x5, 5);
    Inventory_AddItem(0x6, 5);
    Inventory_AddItem(0x14, 2);
    Inventory_AddItem(0x3F, 2);
    Inventory_AddItem(0x40, 3);
    Inventory_AddItem(0x41, 3);
    Inventory_AddItem(0x65, 1);
    Inventory_AddItem(0x6B, 1);
    Inventory_AddItem(0x6E, 1);
    Inventory_AddItem(0x71, 1);
    Inventory_AddItem(0x82, 1);
    Inventory_AddItem(0x90, 1);
    Inventory_AddItem(0xC8, 1);
    Inventory_AddItem(0xD2, 1);
    Inventory_AddItem(0xEB, 1);
    Inventory_AddItem(0xEE, 1);
    Inventory_AddItem(0xF0, 1);
    Inventory_AddItem(0x107, 1);
    Inventory_AddItem(0x12C, 1);
    Inventory_AddItem(0x130, 1);
    Inventory_AddItem(0x136, 1);
    Inventory_AddItem(0x13F, 1);
    Inventory_AddItem(0x155, 1);
    Inventory_AddItem(0x158, 1);
    Inventory_AddItem(0x190, 1);
    Inventory_AddItem(0x1A2, 1);
    Inventory_AddItem(0x1B9, 1);
    Inventory_AddItem(0x320, 1);
    Inventory_AddItem(0x324, 1);
    Inventory_AddItem(0x325, 1);
    Inventory_AddItem(0x328, 1);
    Inventory_AddItem(0x33A, 1);
    Inventory_AddItem(0x35F, 1);
    Inventory_AddItem(0x3DA, 1);
    Inventory_AddItem(0x3E0, 1);
    Inventory_AddItem(0x3E2, 1);
    Inventory_AddItem(0x3E5, 1);
    Inventory_AddItem(0x38E, 1);
    Inventory_AddItem(0x36C, 1);
    Inventory_AddItem(0x36F, 1);
    Inventory_AddItem(0x375, 1);
    Inventory_AddItem(0x380, 1);
    Inventory_AddItem(0x3B7, 1);
    Inventory_AddItem(0x3C7, 1);
    Inventory_AddItem(0x3C9, 1);
    SaveChunk_Init(&save->player_chunk, save_tag_player, 0x10C0, 0x10B0, 0x10A0);
    SaveChunk_Init(&save->map_chunk, save_tag_map, 0x49E0, 0x49D0, 0x49C0);
    SaveChunk_Init(&save->enemy_chunk, save_tag_enemy, 0xA0, 0x90, 0x80);
    SaveChunk_Init(&save->item_chunk, save_tag_item, 0xA0, 0x90, 0x80);
    SaveChunk_Init(&save->stock_chunk, save_tag_stock, 0x2020, 0x2010, 0x2000);
    SaveChunk_Init(&save->end_chunk, save_tag_end, 0x20, 0x10, 0);
}

void Save_BuildOptions(SaveOptions *opts) {
    memset(opts, 0, sizeof(SaveOptions));
    opts->options.brightness = 0x20;
    opts->options.output_mode = 1;
    opts->options.screen_ratio = 0;
    opts->options.vibration = 1;
    opts->options.bgm_level = 0x40;
    opts->options.se_level = 0x40;
    opts->options.unk_6 = 0x40;
    opts->options.control_type = 0;
    opts->options.move_effect = 1;
    opts->options.unk_9 = 1;
    SaveChunk_Init(&opts->options_chunk, save_tag_options, 0x30, 0x20, 0x10);
    SaveChunk_Init(&opts->system_chunk, save_tag_system, 0xA0, 0x90, 0x80);
    SaveChunk_Init(&opts->end_chunk, save_tag_end, 0x20, 0x10, 0);
}

const s8 save_tag_player[0x8] = "PCSa";
const s8 save_tag_map[0x8] = "MAPa";
const s8 save_tag_enemy[0x8] = "ENEa";
const s8 save_tag_item[0x8] = "ITMa";
const s8 save_tag_stock[0x10] = "SCHa";
/* Declared top down: CodeWarrior emits .bss in reverse. */
u8 save_build_bss_004A4970[0x10];
SaveOptions option_image;

#pragma explicit_zero_data on

SaveOptions *option_data = &option_image;
s32 save_build_sdata_00201E04 = 0;
s32 save_build_sdata_00201E08[2] = { 0, 0 };
GameOptions *game_options = &option_image.options;
s32 save_build_sdata_00201E14 = 0;
s32 save_build_sdata_00201E18[2] = { 0, 0 };

#pragma explicit_zero_data reset

void Save_InitOptions(void) {
    Save_BuildOptions(&option_image);
}

void Save_StartNewGame(s32 unused0) {
    Save_BuildGame(&save_image);
    PlayerData_InitNew();
    PlayTime_Reset();
}
