#include "game/data.h"

void Equip_Reset(s32 * unused0) {
    (*gEquipDrawBss_004A28C0) = 0;
    gEquipDrawSbss_002021B0 = 0;
    gEquipDrawSdata_00201D48 = 6;
}
