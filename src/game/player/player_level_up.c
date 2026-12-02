#include "game/sound.h"

void Player_PlayLevelUpSe(s32 variant) {
    if (variant != 0) {
        Snd_PlaySe(SE_BUFF, 0x7F);

        return;
    }

    Snd_PlaySe(SE_RECOVER, 0x7F);
}
