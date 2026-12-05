#include "game/player.h"
#include "sdk/string.h"
#include "game/save.h"
#include "game/item_id.h"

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
    save_data->player.summary.location = AREA_START;
    for (i = ITEM_KEY_FIRST; i <= ITEM_KEY_LAST; i++) {
        memset(&pd->inventory[i], 0, sizeof(pd->inventory[i]));
        memset(Inventory_GetSlotInline(i), 0, sizeof(StockEntry));
    }

    for (i = ITEM_CONSUMABLE_FIRST; i <= ITEM_CONSUMABLE_LAST; i++) {
        if ((u32)(i - ITEM_HEALING_POTION) > 1) {
            Inventory_AddItem(i, 10);
        }
    }

    Inventory_AddItem(ITEM_AMMO_M1911, 5);
    Inventory_AddItem(ITEM_AMMO_M3_SUPER90, 0x14);
    Inventory_AddItem(ITEM_AMMO_SSG69, 5);
    Inventory_AddItem(ITEM_AMMO_GRENADE, 0x1E);
    for (i = ITEM_AMMO2_FIRST; i <= ITEM_AMMO2_LAST; i++) {
        if (i == ITEM_AMMO_INGRAM_M11 || i == ITEM_AMMO_RPK) {
            Inventory_AddItem(i, 0x28);
        } else {
            Inventory_AddItem(i, 5);
        }
    }

    Inventory_AddItem(ITEM_ROUND_HELM, 1);
    Inventory_AddItem(ITEM_SOLID_CROSS_HELM, 1);
    Inventory_AddItem(ITEM_HARD_ARMOR_LIQUID, 1);
    Inventory_AddItem(ITEM_COTTON_ARMOR, 1);
    Inventory_AddItem(ITEM_BREASTPLATE, 1);
    Inventory_AddItem(ITEM_CHIP_GLOVES_133, 1);
    Inventory_AddItem(ITEM_STEEL_ARM_FROST, 1);
    Inventory_AddItem(ITEM_KNUCKLE_DUSTER, 1);
    Inventory_AddItem(ITEM_STEEL_BOOTS, 1);
    Inventory_AddItem(ITEM_RAPID_BRACELET, 1);
    Inventory_AddItem(ITEM_TALISMAN_VENOM, 1);
    Inventory_AddItem(ITEM_RELIC_NAIL, 1);
    Inventory_AddItem(ITEM_SAD_JADE, 1);
    Inventory_AddItem(ITEM_AMETHYST_EYE, 1);
    Inventory_AddItem(ITEM_EARTH_RING, 1);
    Inventory_AddItem(ITEM_GAZER_RING, 1);
    Inventory_AddItem(ITEM_INFIGHT_SWORD, 1);
    Inventory_AddItem(ITEM_HORNED_MALICE, 1);
    Inventory_AddItem(ITEM_EPEE, 1);
    Inventory_AddItem(ITEM_PLATE_SWORD_33F, 1);
    Inventory_AddItem(ITEM_HUNTER_SWORD_SHADE, 1);
    Inventory_AddItem(ITEM_BULKY_SWORD_BLAZE, 1);
    Inventory_AddItem(ITEM_HARPE, 1);
    Inventory_AddItem(ITEM_COURT_AXE, 1);
    Inventory_AddItem(ITEM_HEAVY_AXE, 1);
    Inventory_AddItem(ITEM_SEVER_HEAVY_AXE, 1);
    Inventory_AddItem(ITEM_WOOD_BOW, 1);
    Inventory_AddItem(ITEM_SUPER_BLACKHAWK, 1);
    Inventory_AddItem(ITEM_INGRAM_M11, 1);
    pd->summary.new_game_plus = 1;
    pd->summary.location = AREA_START;
}

static inline void SaveChunk_Init(
        SaveChunk *chunk, const s8 *tag, u32 size, u32 copy_size, u32 data_size) {
    chunk->tag = CHUNK_TAG(tag);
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

    save->player.summary.location = LOCATION_NONE;
    Inventory_AddItem(ITEM_NORMA_DORADO_ASHES, 1);
    Inventory_AddItem(ITEM_HEALING_POTION, 7);
    Inventory_AddItem(ITEM_MAGIC_POTION, 5);
    Inventory_AddItem(ITEM_ANTIDOTE, 5);
    Inventory_AddItem(ITEM_AMMO_M1911, 2);
    Inventory_AddItem(ITEM_AMMO_BLACKHAWK, 2);
    Inventory_AddItem(ITEM_AMMO_SW_NO2, 3);
    Inventory_AddItem(ITEM_AMMO_FLINTLOCK, 3);
    Inventory_AddItem(ITEM_CORONET, 1);
    Inventory_AddItem(ITEM_ROUND_HELM_6B, 1);
    Inventory_AddItem(ITEM_FEEL_ROUND_HELM, 1);
    Inventory_AddItem(ITEM_BARREL_HELM, 1);
    Inventory_AddItem(ITEM_SHISHAK, 1);
    Inventory_AddItem(ITEM_GOGGLES, 1);
    Inventory_AddItem(ITEM_HIDE_QUILT, 1);
    Inventory_AddItem(ITEM_LORICA_HAMATA, 1);
    Inventory_AddItem(ITEM_RATTAN_ARMOR, 1);
    Inventory_AddItem(ITEM_COTTON_ARMOR_EE, 1);
    Inventory_AddItem(ITEM_BELT_MAIL, 1);
    Inventory_AddItem(ITEM_BODY_ARMOR, 1);
    Inventory_AddItem(ITEM_HIDE_GLOVES, 1);
    Inventory_AddItem(ITEM_CHIP_GLOVES, 1);
    Inventory_AddItem(ITEM_LAMELLAR_GLOVES, 1);
    Inventory_AddItem(ITEM_METAL_HAND, 1);
    Inventory_AddItem(ITEM_TACTICAL_GLOVES, 1);
    Inventory_AddItem(ITEM_ARM_PROTECTOR, 1);
    Inventory_AddItem(ITEM_HIDE_BOOTS, 1);
    Inventory_AddItem(ITEM_SHIN_GUARDS, 1);
    Inventory_AddItem(ITEM_COMBAT_BOOTS, 1);
    Inventory_AddItem(ITEM_LOW_SWORD, 1);
    Inventory_AddItem(ITEM_INFIGHT_SWORD_324, 1);
    Inventory_AddItem(ITEM_INFIGHT_SWORD_325, 1);
    Inventory_AddItem(ITEM_HIGH_SWORD, 1);
    Inventory_AddItem(ITEM_PLATE_SWORD, 1);
    Inventory_AddItem(ITEM_KRIS, 1);
    Inventory_AddItem(ITEM_CAUCASUS_SABER, 1);
    Inventory_AddItem(ITEM_HOLY_KNIGHTS_DAGGER, 1);
    Inventory_AddItem(ITEM_DIRK, 1);
    Inventory_AddItem(ITEM_KINJADOR, 1);
    Inventory_AddItem(ITEM_AXE, 1);
    Inventory_AddItem(ITEM_INFIGHT_MACE, 1);
    Inventory_AddItem(ITEM_BREAK_MACE, 1);
    Inventory_AddItem(ITEM_BATTLE_SPIKE, 1);
    Inventory_AddItem(ITEM_HECATE, 1);
    Inventory_AddItem(ITEM_M1911_3B7, 1);
    Inventory_AddItem(ITEM_SW_NO2, 1);
    Inventory_AddItem(ITEM_FLINTLOCK, 1);
    SaveChunk_Init(&save->player_chunk, save_tag_player, sizeof(save->player) + 0x20,
            sizeof(save->player) + 0x10, sizeof(save->player));
    SaveChunk_Init(&save->map_chunk, save_tag_map, sizeof(save->map) + 0x20,
            sizeof(save->map) + 0x10, sizeof(save->map));
    SaveChunk_Init(&save->enemy_chunk, save_tag_enemy, sizeof(save->bestiary) + 0x20,
            sizeof(save->bestiary) + 0x10, sizeof(save->bestiary));
    SaveChunk_Init(&save->item_chunk, save_tag_item, sizeof(save->item_bits) + 0x20,
            sizeof(save->item_bits) + 0x10, sizeof(save->item_bits));
    SaveChunk_Init(&save->stock_chunk, save_tag_stock, sizeof(save->stock) + 0x20,
            sizeof(save->stock) + 0x10, sizeof(save->stock));
    SaveChunk_Init(&save->end_chunk, save_tag_end, sizeof(SaveChunk), 0x10, 0);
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
    SaveChunk_Init(&opts->options_chunk, save_tag_options, sizeof(opts->options) + 0x20,
            sizeof(opts->options) + 0x10, sizeof(opts->options));
    SaveChunk_Init(&opts->system_chunk, save_tag_system, sizeof(opts->slots) + 0x20,
            sizeof(opts->slots) + 0x10, sizeof(opts->slots));
    SaveChunk_Init(&opts->end_chunk, save_tag_end, sizeof(SaveChunk), 0x10, 0);
}

const s8 save_tag_player[0x8] = "PCSa";
const s8 save_tag_map[0x8] = "MAPa";
const s8 save_tag_enemy[0x8] = "ENEa";
const s8 save_tag_item[0x8] = "ITMa";
const s8 save_tag_stock[0x10] = "SCHa";
/* Declared top down: CodeWarrior emits .bss in reverse. */
u8 save_build_unused[0x10];
SaveOptions option_image;

#pragma explicit_zero_data on

SaveOptions *option_data = &option_image;
s32 save_build_unused_a = 0;
s32 save_build_unused_b[2] = { 0, 0 };
GameOptions *game_options = &option_image.options;
s32 save_build_unused_c = 0;
s32 save_build_unused_d[2] = { 0, 0 };

#pragma explicit_zero_data reset

void Save_InitOptions(void) {
    Save_BuildOptions(&option_image);
}

void Save_StartNewGame(s32 unused0) {
    Save_BuildGame(&save_image);
    PlayerData_InitNew();
    PlayTime_Reset();
}
