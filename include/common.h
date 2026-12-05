#ifndef COMMON_H
#define COMMON_H

#include "types.h"

/* An EE address as DMA takes it (the 28-bit physical address) and its uncached alias (the
   0x20000000 segment). On a host neither exists, and both are the address itself. */
#define EE_PHYS(a) ((uptr)(a) & (PLATFORM_PS2 ? 0x0FFFFFFF : ~(uptr)0))
#define EE_UNCACHED(a) ((uptr)(a) | (PLATFORM_PS2 ? 0x20000000 : 0))

/* A file chunk's FOURCC: the four characters as the little-endian u32 the file stores. */
#define CHUNK_ID(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define CHUNK_TAG(s) CHUNK_ID((s)[0], (s)[1], (s)[2], (s)[3])

/* File chunk tags, as the little-endian u32 the file stores. These must use
   CHUNK_ID: mwcc rejects CHUNK_TAG("...") in a case label as an illegal
   constant expression. CHUNK_TAG is for comparisons and initialisers. */
#define TAG_STAM CHUNK_ID('S', 'T', 'A', 'M')
#define TAG_MATL CHUNK_ID('M', 'A', 'T', 'L')
#define TAG_MODL CHUNK_ID('M', 'O', 'D', 'L')
#define TAG_WMRX CHUNK_ID('W', 'M', 'R', 'X')
#define TAG_LMRX CHUNK_ID('L', 'M', 'R', 'X')
#define TAG_GEOM CHUNK_ID('G', 'E', 'O', 'M')
#define TAG_ANIM CHUNK_ID('A', 'N', 'I', 'M')
#define TAG_ASEQ CHUNK_ID('A', 'S', 'E', 'Q')
#define TAG_TRK_ CHUNK_ID('T', 'R', 'K', '_')
#define TAG_ATBL CHUNK_ID('A', 'T', 'B', 'L')
#define TAG_STMI CHUNK_ID('S', 'T', 'M', 'I')
#define TAG_STCI CHUNK_ID('S', 'T', 'C', 'I')
#define TAG_STOI CHUNK_ID('S', 'T', 'O', 'I')
#define TAG_STSI CHUNK_ID('S', 'T', 'S', 'I')
#define TAG_STIM CHUNK_ID('S', 'T', 'I', 'M')
#define TAG_STEM CHUNK_ID('S', 'T', 'E', 'M')
#define TAG_SFXM CHUNK_ID('S', 'F', 'X', 'M')
#define TAG_STTE CHUNK_ID('S', 'T', 'T', 'E')
#define TAG_MXTA CHUNK_ID('M', 'X', 'T', 'a')
#define TAG_TDIC CHUNK_ID('T', 'D', 'I', 'C')
#define TAG_HITM CHUNK_ID('H', 'I', 'T', 'M')
#define TAG_HITG CHUNK_ID('H', 'I', 'T', 'G')
#define TAG_HBBX CHUNK_ID('H', 'B', 'B', 'X')
#define TAG_KAGE CHUNK_ID('K', 'A', 'G', 'E')
#define TAG_KAGM CHUNK_ID('K', 'A', 'G', 'M')
#define TAG_KAGG CHUNK_ID('K', 'A', 'G', 'G')
#define TAG_PARA CHUNK_ID('P', 'A', 'R', 'a')
#define TAG_OBJA CHUNK_ID('O', 'B', 'J', 'a')
#define TAG_CHRA CHUNK_ID('C', 'H', 'R', 'a')
#define TAG_ITEA CHUNK_ID('I', 'T', 'E', 'a')
#define TAG_LTDA CHUNK_ID('L', 'T', 'D', 'a')
#define TAG_FOGA CHUNK_ID('F', 'O', 'G', 'a')
#define TAG_EFFA CHUNK_ID('E', 'F', 'F', 'a')
#define TAG_LTPA CHUNK_ID('L', 'T', 'P', 'a')
#define TAG_SE_A CHUNK_ID('S', 'E', '_', 'a')
#define TAG_SFXB CHUNK_ID('S', 'F', 'X', 'b')
#define TAG_GRPA CHUNK_ID('G', 'R', 'P', 'a')
#define TAG_SCRA CHUNK_ID('S', 'C', 'R', 'a')
#define TAG_SYSA CHUNK_ID('S', 'Y', 'S', 'a')
#define TAG_ROUT CHUNK_ID('R', 'O', 'U', 'T')
#define TAG_MSGA CHUNK_ID('M', 'S', 'G', 'a')
#define TAG_OMDA CHUNK_ID('O', 'M', 'D', 'a')
#define TAG_PCSA CHUNK_ID('P', 'C', 'S', 'a')
#define TAG_MAPA CHUNK_ID('M', 'A', 'P', 'a')
#define TAG_ENEA CHUNK_ID('E', 'N', 'E', 'a')
#define TAG_ITMA CHUNK_ID('I', 'T', 'M', 'a')
#define TAG_SCHA CHUNK_ID('S', 'C', 'H', 'a')
#define TAG_OPTA CHUNK_ID('O', 'P', 'T', 'a')
#define TAG_END CHUNK_ID('E', 'N', 'D', '_')
#define TAG_SNDA CHUNK_ID('S', 'N', 'D', 'a')
#define TAG_SNDB CHUNK_ID('S', 'N', 'D', 'b')
#define TAG_CBDA CHUNK_ID('C', 'B', 'D', 'a')
#define TAG_CPTA CHUNK_ID('C', 'P', 'T', 'a')
#define TAG_STSE CHUNK_ID('S', 'T', 'S', 'E')
#define TAG_SEEA CHUNK_ID('S', 'E', 'E', 'a')
#define TAG_RTTA CHUNK_ID('R', 'T', 'T', 'a')
#define TAG_PTIA CHUNK_ID('P', 'T', 'I', 'a')
#define TAG_ITPM CHUNK_ID('I', 'T', 'P', 'M')
#define TAG_CAPS CHUNK_ID('C', 'A', 'P', 'S')
#define TAG_IRXS CHUNK_ID('I', 'R', 'X', 'S')

/* Types shared across the game code. */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    Vec m[4];
} Mtx;

/* A vector parameter the callee reads with quadword loads. */
typedef Vec CollisionVector[1] __attribute__((aligned(16)));

/* Four floats with no 16-byte alignment (Vec has it). */
typedef struct {
    f32 v[4];
} Float4;

/* A quadword in pieces: GS packets, VU data. */
typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
    f32 f[4];
    Vec v;
    Float4 f4;
} Qword;

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    u8 r, g, b, a;
} Color;

/* One flag byte; bN is the bitfield declared after N bits. */
typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 1;
        u8 b7 : 1;
    } f;
} Flags8;

/* One byte of single-bit flags (Flags8 is the same in a union with the byte). */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} Bits8;

/* Angles in float: PI, a full turn, 1/TWO_PI, and the few angle values the game repeats: a right
   angle, 60 degrees, and the degree-to-radian factor retail uses (short of PI / 180).
   WRAP(x) folds x into [-PI, PI). */
#define PI 3.1415927f
#define TWO_PI 6.2831855f
#define INV_TWO_PI 0.15915494f
#define HALF_PI 1.5707964f
#define PI_OVER_3 1.0471976f
#define DEG_TO_RAD 0.01745f
#define WRAP(x)                                                \
    ((((PI + (x)) - TWO_PI * (s32)(INV_TWO_PI * (PI + (x)))) + \
             ((PI + (x)) < 0.0f ? TWO_PI : 0.0f)) -            \
            PI)

/* Scales from integers. FIX12_SCALE: 4.12 fixed point (1.0 is 0x1000) to float. FIX7_SCALE: a
   byte of 1.7 fixed point to float. RAND16_UNIT: 1/65535, a 16-bit random value to [0, 1]. */
#define FIX12_SCALE 0.000244140625f
#define FIX7_SCALE 0.0078125f
#define RAND16_UNIT 0.000015259022f

static inline f32 u2f(u32 x) {
    return x;
}

static inline u32 umin(u32 a, u32 b) {
    return a > b ? b : a;
}

static inline s32 isZero(s32 x) {
    return !(x != 0);
}

static inline s32 clamp(s32 v, s32 hi) {
    if (v < 0) {
        v = 0;
    }

    if (hi < v) {
        v = hi;
    }

    return v;
}

static inline f32 u2fScale(u32 x, f32 k) {
    f32 f = x;

    return f * k;
}

/* Small records several units share. */

typedef struct {
    Vec p;
    Vec d;
} Rec20;

typedef struct {
    s16 x, y;
} ShortVec2;

typedef struct {
    u8 pad[0x30];
    union {
        f32 v[4];
        Vec vec;
    };
} Rec40a;

typedef struct {
    f32 a;
    f32 b;
} Float2;

typedef struct {
    u16 v[8];
} StatSet;

typedef struct {
    f32 x, z;
} VecXZ;
#endif
