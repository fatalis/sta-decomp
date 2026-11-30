/* Keys: switch case order 0/default,1,2,3 + volatile gCreditsLoadSdata_00201B88/8C, t[2][3] 2D array,
   p via gCreditsLoadBss_004BC2F0.data, q via *(&gCreditsLoadBss_004BC2F0.data) (permuter find). */
/* round 2 near-miss: ee-gcc, s1/s2 swap, switch store merging, &g->data in own register */
#include "common.h"
#include "game/ee.h"
#include "game/ee_types.h"
extern CreditsState gCreditsLoadBss_004BC2F0;
extern volatile f32 gCreditsLoadSdata_00201B88;
extern volatile f32 gCreditsLoadSdata_00201B8C;
void *memset(void *, s32, u32);
void Credits_Setup_0_001E3DD8(void);
s32 Credits_Run_1_001E3EC0(void);

s32 Credits_Load_1_001E3B48(u8 *data, s32 size) {
    CreditsState *g;
    s32 i;
    u32 *h;
    u32 a, b;
    memset(&gCreditsLoadBss_004BC2F0, 0, 0x80);
    if (data != NULL && size != 0) {
        gCreditsLoadBss_004BC2F0.x14 = size;
        gCreditsLoadBss_004BC2F0.x8 = data;
        switch (data[0xB]) {
        case 0: default: gCreditsLoadBss_004BC2F0.x4 = gCreditsLoadSdata_00201B88; break;
        case 1: gCreditsLoadBss_004BC2F0.x4 = 20.0f; break;
        case 2: gCreditsLoadBss_004BC2F0.x4 = gCreditsLoadSdata_00201B8C; break;
        case 3: gCreditsLoadBss_004BC2F0.x4 = 40.0f; break;
        }
        g = &gCreditsLoadBss_004BC2F0;
        if (*(u32 *)(g->x8 + 0xC) != 0) {
            h = (u32 *)(g->x8 + *(u32 *)(g->x8 + 0xC));
            for (i = 0; i < 3; i++) {
                if ((a = h[i + 4]) != 0 && (b = h[i]) != 0) {
                    u8 *p = gCreditsLoadBss_004BC2F0.x8 + a; u8 *q = *(&gCreditsLoadBss_004BC2F0.x8) + b;
                    g->x1C[0][i] = p; g->x1C[1][i] = q;
                }
            }
            Credits_Setup_0_001E3DD8();
        }
        Credits_SetSpeed_0_001E3DB8(0);
        return Credits_Run_1_001E3EC0();
    }
    return -1;
}
