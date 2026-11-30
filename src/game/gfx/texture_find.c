#include "m2c.h"
typedef struct { u8 pad[0x10]; s32 *p; } S;
extern s8 gTextureFindRodata_001FB900[];
extern s8 gTextureFindRodata_001FB901[];
extern s8 gTextureFindRodata_001FB902[];
extern s8 gTextureFindRodata_001FB903[];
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
const s8 gTextureFindRodata_001FB8F8[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(8))) = { 0x54 };
const u8 gTextureFindRodata_001FB8F9[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(1))) = { 0x58 };
const u8 gTextureFindRodata_001FB8FA[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(2))) = { 0x46 };
const u8 gTextureFindRodata_001FB8FB[0x5] __attribute__((section(".rodata"))) __attribute__((aligned(1))) = { 0x4e, 0, 0, 0, 0 };
s8 gTextureFindRodata_001FB900[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(4))) = { 0x54 };
s8 gTextureFindRodata_001FB901[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(1))) = { 0x41 };
s8 gTextureFindRodata_001FB902[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(2))) = { 0x4e };
s8 gTextureFindRodata_001FB903[0x5] __attribute__((section(".rodata"))) __attribute__((aligned(1))) = { 0x49, 0, 0, 0, 0 };
const s8 gTextureFindRodata_001FB908[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(4))) = { 0x54 };
const s8 gTextureFindRodata_001FB909[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(1))) = { 0x54 };
const s8 gTextureFindRodata_001FB90A[0x1] __attribute__((section(".rodata"))) __attribute__((aligned(2))) = { 0x49 };
