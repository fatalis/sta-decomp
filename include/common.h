#ifndef COMMON_H
#define COMMON_H

#include "types.h"

/* Types shared across the game code (from KiskarFisk's shadow-tower-abyss). */
typedef struct { f32 x, y, z, w; } Vec;
typedef struct { Vec m[4]; } Mtx;
typedef Vec CollisionVector[1] __attribute__((aligned(16)));

/* A quadword in pieces: GS packets, VU data. */
typedef union { u128 q; u64 d[2]; u32 w[4]; f32 f[4]; } Qword;
typedef union { u128 q[2]; u32 w[8]; } Qword2;

typedef struct { f32 x, y; } Vec2;
typedef struct { f32 v[4]; } Float4;

typedef struct { u8 r, g, b, a; } Color;
typedef union { u32 w; u8 b[4]; } ColorWord;

/* One flag byte; bN is the bitfield declared after N bits. */
typedef union {
    u8 b;
    struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:1; u8 b7:1; } f;
} Flags8;

typedef union {
    u8 b;
    struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:2; } f;
} Flags8_6x2;

typedef union {
    u8 b;
    struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:2; u8 b6:1; u8 b7:1; } f;
} Flags8_4x2;

/* One byte of single-bit flags (Flags8 is the same in a union with the byte). */
typedef struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:1; u8 b7:1; } Bits8;

/* Angles in float: PI, a full turn, 1/TWO_PI. WRAP(x) folds x into [-PI, PI). */
#define PI 3.1415927f
#define TWO_PI 6.2831855f
#define INV_TWO_PI 0.15915494f
#define WRAP(x) ((((PI + (x)) - TWO_PI * (s32)(INV_TWO_PI * (PI + (x)))) + ((PI + (x)) < 0.0f ? TWO_PI : 0.0f)) - PI)

static inline f32 u2f(u32 x) { return x; }

static inline u32 umin(u32 a, u32 b) { return a > b ? b : a; }

static inline s32 isZero(s32 x) { return !(x != 0); }

static inline s32 clamp(s32 v, s32 hi) { if (v < 0) v = 0; if (hi < v) v = hi; return v; }

static inline f32 u2fScale(u32 x, f32 k) { f32 f = x; return f * k; }

#endif
