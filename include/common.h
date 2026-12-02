#ifndef COMMON_H
#define COMMON_H

#include "types.h"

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
    f32 v[4];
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
