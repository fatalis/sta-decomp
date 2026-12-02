#include "game/player.h"

void Equip_Reset(MenuEvent *ev) {
    equip_menu.cursor = 0;
    equip_menu_slot_pos = 0;
    equip_menu_slot = 6;
}
