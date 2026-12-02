#include "game/sound.h"

void Player_PlayLevelUpSe(s32 variant) {
    if (variant != 0) {
        Snd_PlaySe(SE_BUFF, SE_VOLUME_MAX);

        return;
    }

    Snd_PlaySe(SE_RECOVER, SE_VOLUME_MAX);
}
