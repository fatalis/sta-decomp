#include "game/core.h"
#include "game/data.h"
#include "actor.h"
typedef struct { volatile s32 v; s8 pad[0x24]; } E;
void Pool_Free_2_00128580(void *, void *);
extern u8 gEnemyDataTbl_004A43B0[0x10];
extern u8 gEnemyManagerBss_004A43B4[];
extern u8 gEnemyManagerBss_004A43B8[];
extern u8 gEnemyManagerBss_004A43BC[];
extern u8 gEnemyManagerBss_004A43C8[];
extern u8 gEnemyManagerBss_004A43CC[];
extern u8 gEnemyManagerBss_004A43D0[0x170];

void EnemyMgr_FreeSlot_0_001A5070(Actor ** arg0) {
    s16 idx;
    E *p;

    idx = ((Actor*)*arg0)->dataSlot - 1;
    ((E *)gEnemyManagerBss_004A43BC)[idx].v--;
    if (((E *)gEnemyManagerBss_004A43BC)[idx].v <= 0) {
        if (gEnemyMgrUpdateSdata_00201DA8 == idx && ((E *)gEnemyManagerBss_004A43B4)[idx].v == 0) {
            p = &((E *)gEnemyManagerBss_004A43C8)[idx];
            if (p->v != 0) {
                Pool_Free_2_00128580((void *)(gEnemyListSbss_00202278), (void *)(p->v));
                p->v = 0;
            }
            if (gEnemyMgrUpdateSdata_00201DA8 != -1 && ((E *)gEnemyManagerBss_004A43B8)[gEnemyMgrUpdateSdata_00201DA8].v != 0) {
                Task_RunWrap_0_0014DAB0(((E *)gEnemyManagerBss_004A43B8)[gEnemyMgrUpdateSdata_00201DA8].v);
                ((E *)gEnemyManagerBss_004A43B8)[gEnemyMgrUpdateSdata_00201DA8].v = 0;
            }
            gEnemyMgrUpdateSdata_00201DA8 = -1;
        }
        ((E *)gEnemyManagerBss_004A43B4)[idx].v = 0;
        ((E *)gEnemyDataTbl_004A43B0)[idx].v = -1;
        ((E *)gEnemyManagerBss_004A43CC)[idx].v = 0;
        ((E *)gEnemyManagerBss_004A43D0)[idx].v = 0;
    }
}

/* .bss */
u8 gEnemyManagerBss_004A4540[0x30];
u8 gEnemyManagerBss_004A43D0[0x170];
u8 gEnemyManagerBss_004A43C0[0x10];
u8 gEnemyDataTbl_004A43B0[0x10];
