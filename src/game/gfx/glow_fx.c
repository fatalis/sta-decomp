#include "common.h"
#include "game/gfx.h"
#include "game/data.h"
#include "game/gfx_types.h"
typedef struct { s32 h; f32 x4; f32 x8; char p[0x34]; } E_GlowFx_Stop_0_001E0D30;
typedef struct { s32 h; s32 pad[3]; f32 a[4]; f32 b[4]; f32 x; f32 y; s32 pad2[2]; } E_GlowFx_SetParams_0_001E0F30;
/* a view of GlowFxSlot, not merged */
typedef struct { s32 h; s32 x4, x8, xC; char p[0x20]; f32 x30, x34; char q[8]; } E_GlowFx_Start_0_001E1050;
typedef union { E_GlowFx_Stop_0_001E0D30 a; E_GlowFx_Start_0_001E1050 b; } U_gGlowFxSlots_004BAC50;
extern U_gGlowFxSlots_004BAC50 gGlowFxSlots_004BAC50[16];
extern u8 gGlowFxSbss_002023AC;
extern Vec gMatrixFromData_001F2160;
s32 GlowFx_Stop_0_001E0D30(s32 i, s32 unused, f32 t);
s32 GlowFx_SetParams_0_001E0F30(s32 i, s32 p, s32 q, f32 x, f32 y);
s32 GlowFx_Start_0_001E1050(void);
void Glow_SetParams_0_0015D800(s32, void *, void *, f32, f32);
void sceVu0CopyVector(void *, s32);
s32 Glow_Add_0_0015DBF0(s32, Vec *, Vec *, f32, f32);

/* GlowFx_Update_0_001E0C10 */
void GlowFx_Update_0_001E0C10(f32 dt)
{
    s32 i;
    GlowFxSlot *e = ((GlowFxSlot *)gGlowFxSlots_004BAC50);
    for (i = 0; i < 16; i++, e++) {
        if (e->x0 != -1 && e->x8f != 0.0f) {
            f32 t = e->x4f - dt;
            e->x4f = t;
            if (t < 0.0f) {
                s32 ok;
                if (i < 0 || i >= 16)
                    ok = 0;
                else if (e->x0 == -1)
                    ok = 0;
                else
                    ok = 1;
                if (ok) {
                    Glow_Enable_0_0015DB60(e->x0);
                    e->x0 = -1;
                    gGlowFxSbss_002023AC--;
                }
            } else {
                f32 r = t / e->x8f;
                Glow_SetParams_0_0015D800(e->x0, e->x10b, e->x20, r * e->x30, r * e->x34);
            }
        }
    }
}

/* GlowFx_Stop_0_001E0D30 */

static inline s32 valid_GlowFx_Stop_0_001E0D30(s32 i)
{
    s32 ok;
    if (i < 0 || i >= 16)
        ok = 0;
    else if (gGlowFxSlots_004BAC50[i].a.h == -1)
        ok = 0;
    else
        ok = 1;
    return ok;
}

static inline s32 release(s32 i)
{
    s32 ok;
    if (i < 0 || i >= 16)
        ok = 0;
    else if (gGlowFxSlots_004BAC50[i].a.h == -1)
        ok = 0;
    else
        ok = 1;
    if (!ok)
        return 0;
    Glow_Enable_0_0015DB60(gGlowFxSlots_004BAC50[i].a.h);
    gGlowFxSlots_004BAC50[i].a.h = -1;
    gGlowFxSbss_002023AC--;
    return 1;
}

s32 GlowFx_Stop_0_001E0D30(s32 i, s32 unused, f32 t)
{
    if (!valid_GlowFx_Stop_0_001E0D30(i))
        return 0;
    if (t == 0.0f)
        return release(i);
    gGlowFxSlots_004BAC50[i].a.x4 = t;
    gGlowFxSlots_004BAC50[i].a.x8 = t;
    return 1;
}

/* GlowFx_StopAll_0_001E0E80 */

s32 GlowFx_StopAll_0_001E0E80(void)
{
    s32 i;
    GlowFxSlot *e = ((GlowFxSlot *)gGlowFxSlots_004BAC50);
    for (i = 0; i < 16; i++, e++) {
        s32 ok;
        if (i < 0 || i >= 16)
            ok = 0;
        else if (e->x0 == -1)
            ok = 0;
        else
            ok = 1;
        if (ok) {
            Glow_Enable_0_0015DB60(e->x0);
            e->x0 = -1;
            gGlowFxSbss_002023AC--;
        }
    }
    return 1;
}

/* GlowFx_SetParams_0_001E0F30 */

s32 GlowFx_SetParams_0_001E0F30(s32 i, s32 p, s32 q, f32 x, f32 y)
{
    s32 ok;
    s32 off;
    E_GlowFx_SetParams_0_001E0F30 *e;
    if (i < 0 || i >= 16)
        ok = 0;
    else if (((GlowFxSlot *)gGlowFxSlots_004BAC50)[i].x0 == -1)
        ok = 0;
    else
        ok = 1;
    if (!ok)
        return 0;
    off = i << 6;
    e = (E_GlowFx_SetParams_0_001E0F30 *)((u8 *)((GlowFxSlot *)gGlowFxSlots_004BAC50) + off);
    sceVu0CopyVector(e->a, p);
    sceVu0CopyVector(e->b, q);
    *(f32 *)((u8 *)&((GlowFxSlot *)gGlowFxSlots_004BAC50)[0].x30 + off) = x;
    *(f32 *)((u8 *)&((GlowFxSlot *)gGlowFxSlots_004BAC50)[0].x34 + off) = y;
    Glow_SetParams_0_0015D800(e->h, (void *)p, (void *)q, x, y);
    return 1;
}

/* GlowFx_Start_0_001E1050 */

static inline s32 find(void) {
    s32 i;
    GlowFxSlot *e;
    if (gGlowFxSbss_002023AC == 16) return -1;
    for (i = 0, e = (GlowFxSlot *)gGlowFxSlots_004BAC50; i < 16; i++, e++) if (e->x0 == -1) return i;
    return -1;
}
static inline s32 valid_GlowFx_Start_0_001E1050(s32 i) {
    s32 ok;
    if (i < 0 || i >= 16)
        ok = 0;
    else if (gGlowFxSlots_004BAC50[i].b.h == -1)
        ok = 0;
    else
        ok = 1;
    return ok;
}
static inline void setup(s32 i) {
    s32 ok;
    E_GlowFx_Start_0_001E1050 *f;
    if (i < 0 || i >= 16) ok = 0; else if (gGlowFxSlots_004BAC50[i].b.h == -1) ok = 0; else ok = 1;
    if (ok) {
        f = (E_GlowFx_Start_0_001E1050 *)((s32)(E_GlowFx_Start_0_001E1050 *)gGlowFxSlots_004BAC50 + (i << 6));
        sceVu0CopyVector(f->p, (s32)&gMatrixFromData_001F2160);
        sceVu0CopyVector(f->p + 0x10, (s32)&gZeroVec_003139A0);
        gGlowFxSlots_004BAC50[i].b.x30 = 0.0f;
        gGlowFxSlots_004BAC50[i].b.x34 = 0.0f;
        Glow_SetParams_0_0015D800(f->h, &gMatrixFromData_001F2160, &gZeroVec_003139A0, 0.0f, 0.0f);
    }
}
s32 GlowFx_Start_0_001E1050(void) {
    s32 i = find();
    if (i != -1) {
        s32 h = Glow_Add_0_0015DBF0(0, &gMatrixFromData_001F2160, &gZeroVec_003139A0, 0.0f, 0.0f); E_GlowFx_Start_0_001E1050 *e = &gGlowFxSlots_004BAC50[i].b; e->h = h; gGlowFxSlots_004BAC50[i].b.x4 = 0; gGlowFxSlots_004BAC50[i].b.x8 = 0;
        setup(i);
        gGlowFxSbss_002023AC++;
    }
    return i;
}

/* GlowFx_Init_0_001E1200 */

void GlowFx_Init_0_001E1200(void)
{
    s32 i;
    for (i = 15; i >= 0; i--)
        ((GlowFxSlot *)gGlowFxSlots_004BAC50)[i].x0 = -1;
}
