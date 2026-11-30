#include "m2c.h"
#include "common.h"
typedef struct { f32 v[8]; } V8;
typedef struct { u8 b0:1; u8 b1:1; u8 r:6; } BF;
typedef struct {
    Float4 a;
    V8 b;
    union { u32 w; u8 c[4]; } u;
    u8 pad[0xC];
} Buf;
typedef struct { u8 pad[4]; u32 w; u8 pad2[8]; Float4 a; V8 b; } Src;
void Proj_SpawnFromSource_0_00146980(s8 *o, s32 a1, u32 id);
void Proj_SpawnAttack_0_00146A70(s8 *o, s32 a1, s32 a2, u32 id);
void memset(void *, s32, s32);
Src* EnemyType_Get_0_001A8360(u16);
void MapObj_Hit_0_001B85B0(void *, s32);
s32 Sfx_GetOwner_1_001675D0(s8 *);
void Combat_ProcessHitWrap_0_0013BA60(s32, void *, s32, s32);

/* Proj_SpawnFromSource_0_00146980 */
void Proj_SpawnFromSource_0_00146980(s8 *o, s32 a1, u32 id) {
    Src *s;
    void *p;
    Buf buf;
    if (((BF *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get_0_001A8360(id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.a = s->a;
            buf.b = s->b;
            buf.u.w = s->w;
        }
        p = &buf;
    }
    MapObj_Hit_0_001B85B0(p, a1);
}

/* Proj_SpawnAttack_0_00146A70 */
void Proj_SpawnAttack_0_00146A70(s8 *o, s32 a1, s32 a2, u32 id) {
    Src *s;
    void *p;
    Buf buf;
    if (((BF *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get_0_001A8360(id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.a = s->a;
            buf.b = s->b;
            buf.u.w = s->w;
        }
        p = &buf;
    }
    Combat_ProcessHitWrap_0_0013BA60(Sfx_GetOwner_1_001675D0(o), p, a1, a2);
}
