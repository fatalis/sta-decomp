#include "game/save.h"
#include "sdk/string.h"
#include "game/ui.h"

u8 Option_GetBrightness(void) {
    return game_options->brightness;
}

s32 Option_GetMoveEffect(void) {
    return game_options->move_effect;
}

u8 Option_GetControlType(void) {
    return game_options->control_type;
}

u8 Option_GetOutputMode(void) {
    return game_options->output_mode;
}

u8 Option_GetBgmVolume(void) {
    return game_options->bgm_volume;
}

u8 Option_GetSeVolume(void) {
    return game_options->se_volume;
}

u8 Option_GetVibration(void) {
    return game_options->vibration;
}

u8 Option_GetScreenRatio(void) {
    return game_options->screen_ratio;
}

void Option_Load(GameOptions *o) {
    if (o) {
        memcpy(game_options, o, sizeof(GameOptions));
    }
}

void Option_Store(GameOptions *o) {
    if (o) {
        memcpy(o, game_options, sizeof(GameOptions));
    }
}
