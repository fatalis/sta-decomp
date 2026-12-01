#include "game/data.h"
#include "game/input.h"
#include "game/ui.h"
#include "game/core.h"
#include "game/player.h"
extern u8 D_00222A53[];

s32 Game_GetBusy(void) {
    return gGameRequestSbss_00201EA0;
}

s32 Game_SetBusy(s32 arg0) {
    s32 temp_2;

    temp_2 = gGameRequestSbss_00201EA0;
    gGameRequestSbss_00201EA0 = arg0;
    return temp_2;
}

void Game_RequestTitle(void) {
    gGameMainSbss_00201EA4 = 0;
    gGameRequestSdata_00201C28 = 0x29;
    gGameRequestSbss_00201E9C = 0;
    gGameRequestSbss_00201EA8 = 2;
    gGameMainSbss_00201E98 = 1;
    Vibe_StopAll();
}

/* Start a fade: mode 3 when `out`, else 6, and reset the fade flags.
 * cf. KFIV's Game_StartFadeOut (kfiv-decomp src/game/core/game.c). */

void Game_RequestExit(int out)
{
    if (out)
        gGameRequestSdata_00201C28 = 3;
    else
        gGameRequestSdata_00201C28 = 6;
    gGameMainSbss_00201EA4 = 0;
    gGameRequestSbss_00201EA8 = 0;
    gGameMainSbss_00201E98 = 1;
    gGameRequestSbss_00201E9C = 0;
}

/* Enter mode 0x12 with every fade flag set. cf. Game_RequestExit. */

void Game_RequestMode12A(void)
{
    gGameRequestSdata_00201C28 = 0x12;
    gGameMainSbss_00201EA4 = 1;
    gGameRequestSbss_00201EA8 = 1;
    gGameMainSbss_00201E98 = 1;
    gGameRequestSbss_00201E9C = 1;
}

/* Enter mode 0x12 with only the third fade flag set. cf. Game_RequestExit. */

void Game_RequestMode12B(void)
{
    gGameRequestSdata_00201C28 = 0x12;
    gGameMainSbss_00201EA4 = 0;
    gGameRequestSbss_00201EA8 = 0;
    gGameMainSbss_00201E98 = 1;
    gGameRequestSbss_00201E9C = 0;
}

s32 Game_IsNotFlag19A790(void) { return !Hud_IsHidden(); }

s32 Game_TryRequestEvent(s32 arg0) {
    if ((((u64) ((s64) (*D_00222A53) << 0x3B) >> 0x3F) != 0) && (((s64) (Player_GetHpS16() << 0x30) >> 0x30) <= 0) && (arg0 != 0x28)) {
        return 0;
    }
    if (gGameRequestSbss_00201EA0 != 0) {
        return 0;
    }
    Menu_SetSubMode(arg0 & 0xFF);
    return 1;
}
