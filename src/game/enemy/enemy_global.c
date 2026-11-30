#include "common.h"
#include "m2c.h"
#include "actor.h"
typedef struct { u8 b0 : 3; u8 b3 : 1; u8 b4 : 4; } F;
extern s8 gEnemyGlobalSbss_00201F1C;
extern s8 gEnemyGlobalSbss_00201F18;
extern F D_00222A53[];
void Enemy_SetGlobalFlagF1C_0_0013D680(s8 arg0);
u8 Enemy_GetGlobalFlagF1C_0_0013D690(void);
void Enemy_SetAiDisabled_0_0013D6A0(s8 arg0);
u8 Enemy_IsAiDisabled_0_0013D6B0(void);
f32 Enemy_CalcSpeedScale_0_0013D6C0(Actor *a);
void Enemy_UpdateFade_0_0013D760(Actor *o, f32 dt);
s32 EnemyScr_Event2020_1_00140EF0(Actor *);

/* Enemy_SetGlobalFlagF1C_0_0013D680 */
void Enemy_SetGlobalFlagF1C_0_0013D680(s8 arg0) {
    gEnemyGlobalSbss_00201F1C = arg0;
}

/* Enemy_GetGlobalFlagF1C_0_0013D690 */

u8 Enemy_GetGlobalFlagF1C_0_0013D690(void) {
    return gEnemyGlobalSbss_00201F1C;
}

/* Enemy_SetAiDisabled_0_0013D6A0 */
void Enemy_SetAiDisabled_0_0013D6A0(s8 arg0) {
    gEnemyGlobalSbss_00201F18 = arg0;
}

/* Enemy_IsAiDisabled_0_0013D6B0 */

u8 Enemy_IsAiDisabled_0_0013D6B0(void) {
    return gEnemyGlobalSbss_00201F18;
}

/* Enemy_CalcSpeedScale_0_0013D6C0 */
f32 Enemy_CalcSpeedScale_0_0013D6C0(Actor *a) {
    f32 r;
    if (D_00222A53[0].b3) {
        r = (1.0f - (1.0f - a->def->x290) * (1.0f - a->unk5D4)) * (a->unk5BC * a->unk5C0);
    } else {
        r = a->unk5BC * a->unk5C0;
    }
    if (r > 1.0f) r = 1.0f;
    if (r < 0.0f) r = 0.0f;
    return r;
}

/* Enemy_UpdateFade_0_0013D760 */
void Enemy_UpdateFade_0_0013D760(Actor *o, f32 dt) {
    f32 v;
    f32 t;
    f32 d;

    t = o->unk5D8;
    v = o->unk5D4;
    if (t > dt) t -= dt; else t = 0.0f;
    o->unk5D8 = t;
    if (t > 0.0f) {
        v = 1.0f;
    } else if (o->flags5B4.f.b6 || o->flags5B4.f.b7 || !(u8)EnemyScr_Event2020_1_00140EF0(o)) {
        v += dt / 1.5f;
        if (v > 1.0f) v = 1.0f;
    } else {
        d = o->def->x294;
        if (d == 0.0f) {
            v = 0.0f;
        } else {
            v -= dt / d;
            if (v < 0.0f) v = 0.0f;
        }
    }
    o->unk5D4 = v;
}
