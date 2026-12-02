/* Effects: instances (sfx_system_bss_003407E0, 0x100 of 0xED0 bytes), the nodes of
 * their data (24 of 0x80 in each) and the particles of all of them (the pool
 * sfx_system_sbss_00201FC0, 0x120 each; Fx_SpawnParticle fills one).
 * Members named xNN are not understood. */
#ifndef GAME_FX_H
#define GAME_FX_H

#include "common.h"
#include "game/mdl.h"
#include "game/combat.h"
#include "game/collision.h"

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

/* A curve's keys, in time order. */
typedef struct {
    f32 t;
    f32 v;
} FxKey;

typedef struct {
    f32 t;
    f32 v[3];
} FxKeyVec;

/* Noise modifier: f.b0.. say how it is sampled and applied (b5 times, b6 plus). */
typedef struct {
    u8 x0;
    Bits8 f;
    u8 x2[2];
    f32 x4, x8, xC, x10;
} FxMod;

/* Set of curve results, one per bit of FxEmitter.curveMask. */
/* Set of curve results, one per bit of FxEmitter.curveMask. */
typedef struct {
    Vec v[2];
    f32 rate;
    f32 values[3];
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
/* How an emitter's particles are drawn (FxEmitter.draw, handed to the drawers on its own): what
 * they are, a billboard's GS alpha blend and texture size, and the draw mode of a model's (its
 * depth_sort also sorts billboards, its depth bits set a billboard's TEST and ZBUF). */
typedef struct {
    u32 type : 3; /* 0 sprite, 1 textured sprite, 2 model */
    u32 unk_0_3 : 1;
    u32 alpha_a : 2; /* the GS ALPHA register's fields */
    u32 alpha_b : 2;
    u32 alpha_c : 2;
    u32 alpha_d : 2;
    u32 alpha_fix : 8;
    u32 pabe : 1; /* the GS PABE register */
    u32 tex_anim : 2; /* Fx_UpdateEmitter: how the texture cells are stepped, 0 none */
    u32 tex_w_log2 : 4; /* the texture's width, log2 */
    u32 tex_h_log2 : 4;
    u32 unk_3_7 : 1;
    MdlDrawMode mode; /* 0x04 */
    union { /* 0x08 */
        u64 tex; /* a textured sprite's texture name (Tex_Find) */
        u16 model; /* a model's index in the effect's model list */
    };
    union { /* 0x10 */
        struct {
            u16 u0, v0, u1, v1;
        } uv; /* a textured sprite's texture rectangle */
        struct {
            u16 w, h; /* tex_anim: the size of a cell of the texture */
            u16 count; /* and the number of cells */
            u16 pad_16;
        } cells;
    };
} FxDraw;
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
    union { /* 0x0A */
        u16 xA;
        struct {
            u8 no_fog : 1; /* not faded with the distance to the player */
            u8 unk_A_1 : 7;
        };
    };
    u8 xC[4];
    FxDraw draw; /* 0x10 */
    u16 curveMask; /* 0x28 */
    u16 x2A;
    FxCurve rate; /* 0x2C its emission rate (FxSample.rate); the curves follow in Fx_EvalTrackB's order */
    FxCurveVec x34;
    FxCurve life; /* 0x44 its particles' life (FxSample.values[0]); 0: one particle at a time */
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
/* How an emitter's particles react to a hit: four of these follow its modifiers and the tables
 * x5 and x6 count (Attack_GetParams). */
typedef struct FxHitRule {
    f32 chance; /* percent that the particle ends at the hit */
    f32 bounce; /* Attack_Ricochet: percent of the speed it bounces off a map vertex with */
    u8 pad_8[4];
    union {
        u32 flags; /* 0: unused */
        struct {
            u8 player : 1; /* hits the player */
            u8 enemy_1 : 1; /* hits enemies (Attack_SpawnHitEffect) */
            u8 enemy_2 : 1;
            u8 enemy_3 : 1; /* hits enemies whose ActorMoveParams.unk_1D.b2 is set */
            u8 kind_1 : 1; /* kind_n: map vertices whose CollMeshVertex.unk_0D_0 is n */
            u8 kind_2 : 1;
            u8 kind_3 : 1;
            u8 kind_4 : 1;
            u8 kind_5 : 1;
            u8 kind_6 : 1;
            u8 kind_7 : 1;
            u8 unk_D_3 : 1; /* Attack_SpawnHitEffect: applies whatever its mode */
            u8 unk_D_4 : 4;
        };
    };
} FxHitRule;
/* An emitter's event, four after its hit rules (eight while FxEmitter.b1, the first four
 * skipped): raised by id (Attack_TriggerSfxEvent, Attack_Ricochet, Attack_SpawnHitEffect), it
 * plays its sounds at the particle and does kind. */
typedef struct FxEvent {
    u16 id;
    u16 rule; /* the hit rule whose hit raises it */
    u16 kind; /* 1: spawn effect args[0] (args[1]: 0 at the matrix, 1 aimed); 2: hit */
    u16 unk_6;
    s32 args[4]; /* the enemy type whose attack a hit uses: [0] for kind 2, [3] if above 0 */
    struct {
        u16 id;
        u16 volume;
    } se[4];
} FxEvent;
/* What a particle draws: two per particle in sfx_all_sbss_00201FD0, the one
 * sfx_all_sbss_00201F2C picks drawn while the other is built. Sfx_DrawBillboard sends a sprite's
 * to VU1 as three quadwords; a model particle keeps its instance in it. */
typedef struct {
    f32 x, y, z; /* 0x00 */
    union {
        f32 angle; /* 0x0C a sprite's rotation */
        MdlInst **inst; /* a model's instance */
    };
    sceVu0FVECTOR uv; /* 0x10 the texture rectangle: u0, v0, u1, v1 */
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
} FxPrim;
/* One node of an instance's effect (FxInstance.nodes): the emitter of the same index, the list of
 * its live particles and the record they start from. */
typedef struct {
    s32 off; /* 0x00 of its record in the file data */
    f32 emitted; /* 0x04 */
    u16 head; /* 0x08 first particle, 0xFFFF none */
    u16 count; /* 0x0A live particles */
    s8 child; /* 0x0C node index */
    s8 next; /* 0x0D node index */
    u8 pad_E[2];
    union { /* 0x10 what its particles draw */
        struct Texture *tex; /* a billboard's (Sfx_Create: Tex_Find) */
        MdlRes **model; /* a model emitter's, from the effect's model list */
    };
    u8 pad_14[0xC];
    FxPrim prim; /* 0x20 what its particles start from */
    FxSample sample; /* 0x50 */
} FxNode;
/* A running effect: one of the 0x100 in sfx_system_bss_003407E0, made by Sfx_Create from an
 * effect in a file. Node 0 is the header, nodes 1.. the emitters. */
typedef struct FxInstance {
    Mtx m; /* 0x000 */
    u8 pad_40[0x110];
    CollSegment line; /* 0x150 Sfx_SetLine: where particles start instead of shape, while b15 */
    s32 *owner; /* 0x170 an actor's list slot */
    f32 time; /* 0x174 */
    f32 unk_178;
    f32 alpha; /* 0x17C multiplies its particles' alpha */
    f32 scale; /* 0x180 multiplies its sprites' size and its models' scale */
    f32 rate_scale; /* 0x184 */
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
            u8 b17 : 1; /* attack is set (Sfx_SetAttack) */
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
            u16 node_count : 8;
            u16 h15 : 1;
            u16 g0 : 1;
            u16 g1 : 1;
            u16 g2 : 10;
            u16 g12 : 4;
        };
        u32 flags;
    };
    u8 pad_18C[4];
    FxShape shape; /* 0x190 */
    union { /* 0x210 by node; [0] is the header */
        FxHeader *header;
        FxEmitter *emitters[24];
    };
    FxNode nodes[24]; /* 0x270 */
    MemPoolBlock *file; /* 0xE70 the file holding the effect */
    MemPoolBlock *textures; /* 0xE74 the archive Sfx_Create looks its textures up in */
    s32 unk_E78;
    s32 offset; /* 0xE7C of the effect in the file */
    Attack attack; /* 0xE80 what its hits do, while b17 (FxProc_AreaDamage) */
    Vec unk_EC0;
} FxInstance;
extern FxInstance sfx_system_bss_003407E0[0x100];
/* The system effect file (Sfx_InitSystem) and the models Sfx_LoadStam loaded from it. */
extern MemPoolBlock *sfx_system_sbss_00201FE8;
extern MdlRes **sfx_system_bss_003406E0[0x40];
extern s32 sfx_all_bss_0033F6D0[0x400];
extern s32 sfx_all_sdata_00201CB8;
/* A particle's own state word (FxParticle.state), as its FxProc uses it. */
typedef union {
    u32 w;
    struct FxInstance *
            child; /* an effect it started (FxProc_HomingProjectile; FxProc_ReleaseChild stops it) */
    f32 timer; /* FxProc_AreaDamage: time since the last hit */
    struct {
        u16 target; /* the enemy's Enemy_GetCurrentParamIdx, 0 none */
        u8 to_point; /* no enemy: it flies at unk_B0 */
        u8 unk_3;
    } seek; /* FxProc_InitSeekCone, FxProc_SeekEnemyInCone */
    struct {
        u8 phase : 3; /* stepped when a phase is done */
        u8 unk_0_3 : 5;
    } chase; /* FxProc_ChaseEnemy */
} FxProcState;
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
    FxProcState state; /* 0x0A8 */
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
/* What a particle does (FxEmitter.proc picks one): init when Fx_SpawnParticle makes it, update
 * every frame from Fx_UpdateEmitter, end when Sfx_UpdateInstance lets it go. */
typedef struct {
    void (*init)(FxParticle *o);
    void (*update)(FxParticle *o, f32 dt);
    void (*end)(FxParticle *o);
} FxProc;
/* Per proc, which of Fx_UpdateEmitter's own steps the proc does instead. */
typedef union {
    u16 bits;
    struct {
        u8 moves : 1; /* spin and the velocity, acceleration and drag step */
        u8 sizes : 1; /* the draw record's size from the particle's scale */
        u8 faces : 1; /* turning the particle to its direction of travel */
    };
} FxProcFlags;
extern FxProcFlags fx_proc_flags_001F1E60[0x20];
extern FxProc fx_proc_table_001F1EA0[29];
FxProcFlags FxTable_GetFlags(u16 i);
s32 FxTable_CallInit(u16 i, FxParticle *o);
s32 FxTable_CallUpdate(u16 i, FxParticle *o, f32 dt);
s32 FxTable_CallEnd(u16 i, FxParticle *o);
extern FxPrim (*sfx_all_sbss_00201FD0)[2];
/* The particle pool's lists (sfx_system_sbss_00201FD4), by particle index; 0xFFFF ends one. */
typedef struct {
    u16 prev;
    u16 next;
    u16 sibling;
} FxLink;
extern FxLink *sfx_system_sbss_00201FD4;
extern u16 sfx_system_sbss_00201FD8;
extern u16 sfx_all_sdata_00201C9C, sfx_system_sdata_00201CA0, sfx_all_sdata_00201CA4;
extern s32 sfx_all_sbss_00201FB0;
extern u16 fx_spawn_sbss_00201FDC;
extern u8 sfx_all_sbss_00201FE0;
extern s32 sfx_all_sbss_00201FE4;
extern s32 fx_sbss_00201F98;
extern s32 fx_sbss_00201F9C;
extern struct Texture *fx_sbss_00201FA0;
extern s32 sfx_all_sdata_00201C98;
extern s32 sfx_all_sdata_00201CA8;
extern s32 sfx_create_sdata_00201CAC;
extern u32 sfx_system_sbss_00201FAC;
extern s32 sfx_system_sdata_00201CB0;
#endif
