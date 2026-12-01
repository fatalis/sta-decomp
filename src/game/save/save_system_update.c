#include "game/data.h"
#include "game/ee.h"
#include "game/save.h"
#include "sdk/string.h"
extern s32 gSaveSystemStartSbss_002023DC;
extern s32 gSaveSystemStepBss_004BC380[];

s32 SaveSys_Update(void) {
    s32 r;
    if (gSaveSystemStepSbss_002023D8 < 0) {
        gSaveSystemStepSbss_002023D8 = 0;
        gSaveSystemStartSbss_002023DC = 1;
    }
    r = Mc_Update();
    if (0 < r) {
        return 0;
    }
    switch (gSaveSystemStartSbss_002023DC) {
    case 0: break;
    case 1: SaveSys_StepCheckSpace(r); break;
    case 2: SaveSys_StepScan(r); break;
    case 5: SaveSys_StepSave(r); break;
    case 6: SaveSys_StepLoad(r); break;
    case 3: SaveSys_StepCheckCard(r); break;
    case 4: SaveSys_StepUnformat(r); break;
    }
    return 0;
}


s32 SaveSys_Init(s32 arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4) {
    s32 var_4_2;
    s32 *var_4;
    s32 var_3;
    s32 *var_16;
    s32 *var_3_2;

    var_16 = (s32 *) (arg2);
    if (gSaveSystemStartSbss_002023B8 != 0) {
        return -1;
    }
    if (Mc_Init() != 0) {
        return -1;
    }
    gSaveSystemStepSbss_002023E4 = arg0;
    gSaveSystemStepSbss_002023E0 = arg1;
    gSaveSystemStepSbss_002023E8 = 0;
    gSaveSystemStartSbss_002023D0 = 0;
    gSaveSystemStepSbss_002023D4 = 0;
    memset(gSaveSystemStepBss_004BCBC0, 0, 0x206);
    gSaveSystemStepSbss_002023C8 = arg3;
    var_4 = (s32 *) (gSaveSystemStepBss_004BCF40);
    gSaveSystemStepSbss_002023C4 = arg4;
    var_3 = 0xF1;
    gSaveSystemStartSbss_002023CC = 0;
    do {
        var_3 -= 1;
        *var_4 = *var_16;
        var_16 = (s32*)((u8 *)var_16 + 4);
        var_4 = (s32*)((u8 *)var_4 + 4);
    } while (var_3 > 0);
    var_4_2 = 0;
    var_3_2 = (s32 *) (gSaveSystemStepBss_004BC380);
    do {
        M2C_FIELD(var_3_2, s32 *, 0) = 0;
        M2C_FIELD(var_3_2, s32 *, 4) = 0;
        var_4_2 += 1;
        M2C_FIELD(var_3_2, s32 *, 8) = 0;
        M2C_FIELD(var_3_2, s32 *, 0xC) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x10) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x14) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x18) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x1C) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x20) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x3C0) = 0;
        M2C_FIELD(var_3_2, s32 *, 0x3C4) = 0;
        var_3_2 = (s32*)((u8 *)var_3_2 + 0x400);
    } while (var_4_2 < 2);
    gSaveSystemStepSbss_002023D8 = 0;
    gSaveSystemStartSbss_002023DC = 1;
    gSaveSystemStartSbss_002023B8 = 1;
    return 0;
}

/* .rodata */
const int gSaveSystemUpdateRodata_0020186C[0x1] = { 0 };
