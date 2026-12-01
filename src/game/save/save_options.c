#include "common.h"
/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_004A4880[0x8];

void Save_InitOptions(void) {
    Save_BuildOptions(D_004A4880);
}
