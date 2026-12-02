#include "game/player.h"

void Equip_Reset(MenuEvent *ev) {
    equip_draw_bss_004A28C0.cursor = 0;
    equip_draw_sbss_002021B0 = 0;
    equip_draw_sdata_00201D48 = 6;
}
