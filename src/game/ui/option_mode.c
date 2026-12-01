#include "game/save.h"
#include "sdk/string.h"
#include "game/ui.h"

u8 Option_GetBrightness(void) {
    return game_options_00201E10->brightness;
}

s32 Option_GetMoveEffect(void) {
    return game_options_00201E10->move_effect;
}

u8 Option_GetControlType(void) {
    return game_options_00201E10->control_type;
}

u8 Option_GetOutputMode(void) {
    return game_options_00201E10->output_mode;
}

u8 Option_GetBgmVolume(void) {
    return game_options_00201E10->bgm_volume;
}

u8 Option_GetSeVolume(void) {
    return game_options_00201E10->se_volume;
}

u8 Option_GetVibration(void) {
    return game_options_00201E10->vibration;
}

u8 Option_GetScreenRatio(void) {
    return game_options_00201E10->screen_ratio;
}

void Option_Load(GameOptions *o) {
    if (o) {
        memcpy(game_options_00201E10, o, sizeof(GameOptions));
    }
}

void Option_Store(GameOptions *o) {
    if (o) {
        memcpy(o, game_options_00201E10, sizeof(GameOptions));
    }
}
