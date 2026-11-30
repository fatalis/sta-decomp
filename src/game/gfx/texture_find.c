#include "m2c.h"
typedef struct { u8 pad[0x10]; s32 *p; } S;
extern const s8 gTextureFindRodata_001FB900[];
extern const s8 gTextureFindRodata_001FB901[];
extern const s8 gTextureFindRodata_001FB902[];
extern const s8 gTextureFindRodata_001FB903[];
s32 Tex_FindAnim_0_0016FF80(S *arg0);
s32 Node_FindById_2_0014DCD0(s32, s32);

/* Tex_FindAnim_0_0016FF80 */
s32 Tex_FindAnim_0_0016FF80(S *arg0) {
    s32 v = Node_FindById_2_0014DCD0(*arg0->p, gTextureFindRodata_001FB900[0] | (gTextureFindRodata_001FB901[0] << 8) | (gTextureFindRodata_001FB902[0] << 0x10) | (gTextureFindRodata_001FB903[0] << 0x18));
    if (v == 0) {
        return 0;
    }
    return v - *arg0->p;
}

/* .rodata */
#pragma explicit_zero_data on
const s8 gTextureFindRodata_001FB8F8[8] = "TXFN";
const s8 gTextureFindRodata_001FB900[8] = "TANI";
const s8 gTextureFindRodata_001FB908[0x1] = { 0x54 };
const s8 gTextureFindRodata_001FB909[0x1] __attribute__((aligned(1))) = { 0x54 };
const s8 gTextureFindRodata_001FB90A[0x1] __attribute__((aligned(2))) = { 0x49 };
