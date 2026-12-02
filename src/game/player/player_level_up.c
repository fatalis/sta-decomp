#include "game/sound.h"

void Player_PlayLevelUpSe(s32 variant) {
    if (variant != 0) {
        Snd_PlaySe(0x140, 0x7F);

        return;
    }

    Snd_PlaySe(0x13C, 0x7F);
}
