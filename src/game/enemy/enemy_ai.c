#include "game/enemy.h"
#include "game/entity.h"
#include "game/data.h"
#include "sdk/string.h"
#include "game/core.h"

#define B613(a) ((a)->enemy.unk_63)
#define F614(a) ((a)->enemy.unk_64)

static inline void g(Actor *a, s32 k) {
    if (Enemy_Get5B0b7(a)) {
        Enemy_ExecMoveCmd(a, k);
    } else {
        Enemy_ExecMoveCmdInt(a, k);
    }
    Enemy_UpdateMovement(a);
    F614(a) = u2f(B613(a)) / 10.0f;
}

void Enemy_UpdateAI(Actor *a_in, f32 dt) {
    Actor *a = (Actor *)a_in;
    f32 x0, y0, z0;
    f32 x1, y1, z1;
    f32 r;
    s32 busy;
    u8 m;

    if (Enemy_Get5B4b5(a) && Enemy_IsDead(a)) {
        return;
    }
    busy = (u8)Enemy_IsOnScreen((Actor *)a, NULL);
    EnemyScr_Event200F(a, Enemy_SelectAttack(a, &x0, &y0, &z0), x0, y0, z0, dt);
    r = Combat_CalcHitAngle(a, &x1, &y1, &z1);
    a->enemy.unk_111 = EnemyScr_Event2026(a, a->enemy.unk_111, Enemy_Get5B6b4(a), r, x1, y1, z1);
    F614(a) -= dt;
    if (F614(a) <= 0.0f) {
        if (Enemy_Get5B0b7(a)) {
            Enemy_ExecMoveCmd(a, 0);
        } else {
            Enemy_ExecMoveCmdInt(a, 0);
        }
        if (!Enemy_IsDead(a) && !(u8)busy) {
            Enemy_CopyVec660(a, &a->enemy.unk_70[0]);
            Enemy_CopyVec670(a, &a->enemy.unk_70[1]);
            B613(a) = 0xFA;
        }
        Enemy_UpdateMovement(a);
        F614(a) = u2f(B613(a)) / 10.0f;
    }
    if ((u8)Enemy_TurnTowardTarget(a, dt)) {
        m = Enemy_UpdateMovement(a);
        if (m == 1) {
            g(a, 1);
        } else if (m == 2) {
            g(a, 2);
        }
    }
}

void Enemy_InitState(Actor *a0) {
    EnemyState *p;
    Attack *r;
    u32 m;
    u32 n;
    u32 k;

    p = &a0->enemy;
    memset(p, 0, sizeof(EnemyState));
    Enemy_UpdateModelMatrix(a0);
    p->flag_words[0] = 0;
    p->flag_words[1] = 0;
    p->unk_0_0 = 0;
    p->unk_0_1 = 0;
    p->unk_0_2 = 0;
    p->unk_0_3 = 0;
    p->unk_0_7 = 0;
    p->unk_1_0 = 0;
    p->unk_1_1 = 0;
    p->unk_1_2 = 0;
    p->unk_1_3 = 0;
    p->unk_1_4 = 0;
    p->unk_1_5 = 0;
    p->unk_1_6 = 0;
    p->unk_1_7 = 0;
    p->unk_2_0 = 0;
    p->unk_2_1 = 0;
    p->unk_2_2 = 0;
    p->unk_2_3 = 0;
    p->unk_2_4 = 0;
    p->unk_2_6 = (Enemy_GetMoveParams(a0)->unk_1C_0 == 2) ? 3 : 0;
    p->unk_3_0 = 0;
    p->unk_3_2 = 0;
    p->unk_3_3 = 0;
    p->unk_3_4 = 0;
    p->unk_3_6 = 0;
    p->unk_3_7 = 0;
    p->unk_4_0 = 0;
    p->unk_4_1 = 0;
    p->unk_4_2 = 0;
    p->unk_4_3 = 0;
    p->unk_4_4 = 0;
    p->unk_4_5 = 1;
    p->unk_4_6 = 0;
    p->unk_4_7 = 0;
    p->unk_5_0 = 0;
    p->unk_5_4 = 0;
    p->unk_5_6 = 0;
    p->unk_5_7 = 0;
    p->unk_6_0 = 0;
    p->unk_6_1 = 0;
    p->unk_6_2 = 0;
    p->unk_6_3 = 0;
    p->unk_6_4 = 0;
    p->unk_6_5 = 0;
    p->unk_7_2 = 0;
    p->unk_7_3 = 0;
    p->unk_7_4 = 0;
    p->unk_7_5 = 0;
    p->unk_7_6 = 0;
    p->unk_7_7 = 0;
    p->unk_08[0] = 1.0f;
    p->unk_08[1] = 1.0f;
    p->unk_08[2] = 1.0f;
    p->unk_08[3] = 0.0f;
    p->unk_08[4] = 1.0f;
    p->unk_08[5] = 0.0f;
    p->unk_08[6] = 0.0f;
    p->unk_08[7] = 1.0f;
    p->unk_08[8] = 0.0f;
    p->unk_2C = Enemy_GetPositionPtr(a0)->y;
    p->unk_30[0] = 0.0f;
    p->unk_4C[0] = 0;
    p->unk_30[1] = 0.0f;
    p->unk_4C[1] = 0;
    p->unk_30[2] = 0.0f;
    p->unk_4C[2] = 0;
    p->unk_30[3] = 0.0f;
    p->unk_4C[3] = 0;
    p->unk_30[4] = 0.0f;
    p->unk_4C[4] = 0;
    p->unk_30[5] = 0.0f;
    p->unk_4C[5] = 0;
    p->unk_30[6] = 0.0f;
    p->unk_4C[6] = 0;
    p->unk_30[7] = 0.0f;
    p->unk_53 = 0;
    p->unk_54 = 0;
    p->unk_58 = -1;
    p->unk_59 = -1;
    p->unk_5A = -1;
    p->unk_5B = 0;
    p->unk_60 = 0;
    p->unk_61 = 0;
    p->unk_62 = 2;
    p->unk_63 = 10;
    p->unk_64 = 0.0f;
    Enemy_CopyPosition(a0, &p->unk_70[0]);
    Enemy_CopyRotation(a0, &p->unk_70[1]);
    Enemy_CopyPosition(a0, &p->unk_70[2]);
    Enemy_CopyRotation(a0, &p->unk_70[3]);
    Enemy_CopyPosition(a0, &p->unk_70[4]);
    Enemy_CopyRotation(a0, &p->unk_70[5]);
    Enemy_CopyPosition(a0, &p->unk_70[6]);
    Enemy_CopyRotation(a0, &p->unk_70[7]);
    p->unk_F0.x = 0.0f;
    p->unk_F0.y = 0.0f;
    p->unk_F0.z = 0.0f;
    p->unk_F0.w = 0.0f;
    r = Enemy_GetAttacks(a0);
    p->unk_100 = r[7].unk_34;
    p->unk_102 = r[7].unk_36;
    p->unk_104[0] = 0;
    p->unk_104[1] = 0;
    p->unk_108 = 0;
    p->unk_109 = 0;
    p->unk_10A = 0;
    p->unk_10C = 0.0f;
    p->unk_110 = 0xFF;
    p->unk_111 = 0;
    p->unk_120 = -1;
    p->unk_122 = -1;
    p->unk_124 = 0;
    p->unk_125 = 0;
    p->unk_126 = 0;
    Enemy_CopyPosition(a0, &p->unk_130[0]);
    Enemy_CopyPosition(a0, &p->unk_130[1]);
    Enemy_CopyPosition(a0, &p->unk_130[2]);
    m = Enemy_GetMaxHp(a0);
    m *= Enemy_GetParamByte6(a0);
    k = Rand_Range(100);
    n = k * m;
    Enemy_AddHp(a0, -(n / 10000));
    Enemy_Set5B1b3IfUnlocked(a0, 1);
    Enemy_Set5B4b3(a0, 1);
    Enemy_Set5C8(a0, 0.5f);
    Enemy_Set5C0(a0, 0.0f);
    if (a0->area == 0) {
        a0->unk_710 = enemy_ai_sbss_00201F10;
        enemy_ai_sbss_00201F10++;
    }
    EnemyScr_EventInit(a0);
}

u8 enemy_ai_sbss_00201F10;
