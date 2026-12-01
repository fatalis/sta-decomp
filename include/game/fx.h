/* Effects: instances (sfx_system_bss_003407E0, 0x100 of 0xED0 bytes), the nodes of
 * their data (24 of 0x80 in each) and the particles of all of them (the pool
 * sfx_system_sbss_00201FC0, 0x120 each; Fx_SpawnParticle fills one).
 * Members named xNN are not understood. */
#ifndef GAME_FX_H
#define GAME_FX_H

#include "common.h"
#include "game/mdl.h"

/* Curve headers: a constant, or n keys (at keys, in words, after the modifiers)
 * and the modifier to apply (low 4 bits, 0xF none). */
typedef struct {
    f32 v[3];
    u16 keys;
    u8 n;
    u8 mod;
} FxCurveVec;

typedef struct {
    f32 v;
    u16 keys;
    u8 n;
    u8 mod;
} FxCurve;

/* Noise modifier: f.b0.. say how it is sampled and applied (b5 times, b6 plus). */
typedef struct {
    u8 x0;
    Bits8 f;
    u8 x2[2];
    f32 x4, x8, xC, x10;
} FxMod;

/* Set of curve results, one per bit of FxEmitter.curveMask. */
typedef struct {
    union {
        Vec v[2];
        struct {
            f32 x0, x4, x8, xC;
            f32 x10, x14, x18, x1C;
        };
    };
    f32 rate;
    union {
        f32 values[3];
        struct {
            f32 x24, x28, x2C;
        };
    };
} __attribute__((aligned(16))) FxSample;
/* The first record of an effect's file data. */
typedef struct {
    u16 period; /* 0x00 in frames */
    u8 x2[2];
    u8 shape; /* 0x04 what FxShape is: 0 sphere, 1 line, 2 box */
    u8 x5;
    u8 modCount; /* 0x06 */
    u8 x7;
    u16 x8;
    u16 curveMask; /* 0x0A */
    FxCurveVec vecs[6]; /* 0x0C FxShape's, bits 0..5 */
    FxCurve values[5]; /* 0x6C FxShape's x60.., bits 6..10 */
    union { /* 0x94 */
        struct {
            u8 loop : 1;
            u8 aim : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 4;
        };
        u8 flags;
    };
    u8 x95[3];
    FxMod mods[1]; /* 0x98 */
} FxHeader;
/* Where particles start. */
typedef struct {
    union {
        Vec v[6];
        struct {
            Vec r[4];
            Vec x40;
            Vec x50;
        };
    };
    f32 x60, x64, x68, x6C, x70, x74;
    u8 x78[8];
} __attribute__((aligned(16))) FxShape;
/* Emitter record in the effect's file data. */
typedef struct {
    u16 period; /* 0x00 in frames */
    u8 x2[2];
    u8 x4, x5, x6;
    union { /* 0x07 */
        u8 x7;
        struct {
            u8 loop : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 local : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
        };
    };
    u16 proc; /* 0x08 FxTable index */
    u16 xA;
    u8 xC[4];
    union { /* 0x10 */
        struct {
            u8 type : 3;
            u8 x10hi : 5;
        }; /* 0, 1 billboard, 2 model */
        u8 x10;
    };
    u8 x11;
    u16 x12a : 5;
    u16 x12k : 2;
    u16 x12w : 4;
    u16 x12h : 4;
    u16 x12b15 : 1;
    union { /* 0x14 */
        u8 x14;
        struct {
            u8 x14lo : 4;
            u8 x14b4 : 1;
            u8 x14hi : 3;
        };
    };
    u8 x15[0xB];
    u16 x20, x22, x24, x26;
    u16 curveMask; /* 0x28 */
    u16 x2A;
    FxCurve x2C; /* curves, in Fx_EvalTrackB's order from here */
    FxCurveVec x34;
    FxCurve rate; /* 0x44 0 means one shot */
    FxCurveVec x4C;
    FxCurve x5C;
    FxCurve x64;
    FxCurve x6C;
    FxCurveVec x74;
    FxCurveVec x84;
    FxCurve x94;
    FxCurveVec x9C;
    FxCurve xAC;
    FxCurve xB4;
    FxCurve xBC;
    FxCurveVec xC4;
    FxCurveVec xD4;
    FxCurve xE4;
    FxCurve xEC;
    FxCurve xF4;
    FxCurve xFC;
    u8 x104[4];
    FxMod mods[1]; /* 0x108 x4 of them, then x7's tables and the keys */
} FxEmitter;
/* What a particle draws: two per particle in sfx_all_sbss_00201FD0, the one
 * sfx_all_sbss_00201F2C picks drawn while the other is built. Sfx_DrawBillboard sends a sprite's
 * to VU1 as three quadwords; a model particle keeps its instance in it. */
typedef struct {
    f32 x, y, z; /* 0x00 */
    union {
        f32 angle; /* 0x0C a sprite's rotation */
        MdlInst **inst; /* a model's instance */
    };
    f32 uv[4]; /* 0x10 the texture rectangle: u0, v0, u1, v1 */
    union {
        f32 size[2]; /* 0x20 a sprite's width and height */
        u16 scale[3]; /* a model's */
    };
    union {
        u32 rgba; /* 0x28 */
        struct {
            u8 r, g, b, a;
        };
    };
    union {
        u16 prim : 11; /* 0x2C GS PRIM: primitive, shading, texture, fog, blending, uv */
        struct {
            u16 prim_lo : 10; /* Fx_SpawnParticle clears the fog bit of a model's */
            u16 b10 : 1;
            u16 b11 : 1;
            u16 b12 : 1; /* Fx_UpdateEmitter: angle is in an odd half turn */
            u16 b13 : 1;
            u16 b14 : 2;
        };
    };
    u8 c0 : 1; /* 0x2E */
    u8 c1 : 1;
    u8 c2 : 6;
    u8 pad_2F;
} __attribute__((aligned(16))) FxPrim;
typedef struct {
    s32 off; /* 0x00 of its record in the file data */
    f32 emitted; /* 0x04 */
    u16 head; /* 0x08 first particle, 0xFFFF none */
    u16 count; /* 0x0A live particles */
    s8 child; /* 0x0C node index */
    s8 next; /* 0x0D node index */
    u8 xE[2];
    s32 x10; /* 0x10 texture or model */
    u8 x14[0xC];
    FxPrim prim; /* 0x20 what its particles start from */
    union { /* 0x50 */
        FxSample sample;
        struct {
            f32 x50, x54, x58, x5C, x60, x64, x68, x6C, x70, x74, x78, x7C;
        };
    };
} __attribute__((aligned(16))) FxNode;
typedef struct {
    Mtx m; /* 0x000 */
    u8 x40[0x110];
    Vec x150;
    Vec x160;
    s32 *owner; /* 0x170 an actor's list slot */
    f32 time; /* 0x174 */
    f32 x178;
    f32 x17C;
    f32 x180;
    f32 rateScale; /* 0x184 */
    union { /* 0x188 */
        struct {
            u8 active : 1;
            u8 visible : 1;
            u8 b2 : 1;
            u8 stop : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
            u8 b8 : 1;
            u8 b9 : 1;
            u8 b10 : 1;
            u8 b11 : 1;
            u8 b12 : 1;
            u8 b13 : 1;
            u8 b14 : 1;
            u8 b15 : 1;
            u8 b16 : 1;
            u8 b17 : 1;
            u8 b18 : 1;
            u8 b19 : 1;
            u8 b20 : 1;
            u8 b21 : 1;
            u8 b22 : 1;
            u8 b23 : 1;
        };
        struct {
            u16 h0 : 1;
            u16 h1 : 1;
            u16 h2 : 1;
            u16 h3 : 1;
            u16 h4 : 1;
            u16 h5 : 1;
            u16 h6 : 1;
            u16 nodeCount : 8;
            u16 h15 : 1;
            u16 g0 : 1;
            u16 g1 : 1;
            u16 g2 : 10;
            u16 g12 : 4;
        };
        struct {
            u8 x188, x189, x18A;
        };
        s32 flags;
    };
    u8 x18C[4];
    FxShape shape; /* 0x190 */
    union { /* 0x210 by node; [0] is the header */
        FxHeader *header;
        FxEmitter *emitters[24];
    };
    FxNode nodes[24]; /* 0x270 */
    s8 **xE70;
    s8 **xE74;
    s32 xE78;
    s32 xE7C;
    u8 xE80[0x40];
    Vec xEC0;
} FxInstance;
/* One particle of the pool sfx_system_sbss_00201FC0 (Fx_SpawnParticle fills one). 0x20..0x87 are
 * its emitter's curves, which Fx_UpdateEmitter evaluates every frame; the FxTable procs read
 * unk_50 and unk_60 as their parameters and keep their own state from 0xA8. */
typedef struct {
    Vec pos; /* 0x000 */
    Vec vel; /* 0x010 */
    Vec accel; /* 0x020 added to vel every frame */
    f32 unk_30[4]; /* [3] the speed of angle */
    Vec color; /* 0x040 r, g, b, a: the draw record's colour */
    Vec unk_50;
    f32 unk_60[4];
    Vec scale; /* 0x070 a sprite's width and height, a model's scale */
    f32 drag; /* 0x080 vel loses this percentage of itself every frame */
    f32 frame; /* 0x084 the sprite sheet cell, a model's motion frame */
    f32 life; /* 0x088 0 ends it */
    f32 time; /* 0x08C */
    FxInstance *inst; /* 0x090 */
    u16 node; /* 0x094 index into inst->nodes and emitters */
    u8 emitted[8]; /* 0x096 per child node */
    u16 id; /* 0x09E own index in the pool */
    u16 parent; /* 0x0A0 index, 0xFFFF none */
    u8 pad_A2[2];
    f32 angle; /* 0x0A4 about unk_30 */
    s32 unk_A8;
    u8 pad_AC[4];
    union {
        Vec unk_B0;
        u16 hit_ids[8]; /* 0x0B0 FxProc_AreaDamage: enemies already hit, 0xFFFF free */
    };
    Mtx m; /* 0x0C0 */
    Vec unk_100;
    s32 sound; /* 0x110 channel, -1 none */
    u8 active : 1; /* 0x114 */
    u8 b1 : 1;
    u8 dead : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 local : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad_115[0xB];
} FxParticle;
extern FxParticle *sfx_system_sbss_00201FC0;
extern FxPrim (*sfx_all_sbss_00201FD0)[2];
/* The particle pool's lists (sfx_system_sbss_00201FD4), by particle index; 0xFFFF ends one. */
typedef struct {
    u16 prev;
    u16 next;
    u16 sibling;
} FxLink;
#endif
