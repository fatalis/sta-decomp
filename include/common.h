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


/* Plain records the units spelled alike, named by their shape (rename when the use is clear). */
typedef struct { s32 x0; s32 x4; } Word2;
typedef struct { s32 a; s32 b; s32 c8; s32 c; } Word4;
typedef struct { s32 a, b; } Rec8;
typedef struct { Vec p; Vec d; } Rec20;
typedef struct { s32 x0; s32 x4; s32 x8; } Word3;
typedef struct { u128 q[4]; } Quad4;
typedef struct { u128 a, b; } Rec20B;
typedef struct { s32 w[16]; } Word16;
typedef struct { unsigned char : 2; unsigned char f : 1; char pad[15]; } Rec10;
typedef struct { unsigned char f : 1; char pad[15]; } Rec10B;
typedef union { u128 q; Vec v; } Rec10C;
typedef struct { s32 a, b, c, d; } Rec10D;
typedef struct { u64 a; u64 b; } Dword2;
typedef struct { Vec m[2]; } Rec20C;
typedef struct { Vec s; Vec e; } Rec20D;
typedef struct { s32 *p; } Rec4;
typedef struct { s32 v[12]; } Word12;
typedef struct { s32 x, y, z, w; } Rec10E;
typedef union { u128 q; u64 d[2]; } Rec10F;
typedef struct { s16 x, y; } Rec4B;
typedef struct { unsigned char : 4; unsigned char f : 1; char pad[15]; } Rec10G;
typedef struct { unsigned char : 1; unsigned char f : 1; char pad[15]; } Rec10H;
typedef struct { unsigned char : 3; unsigned char f : 1; char pad[3]; } Rec4C;
typedef struct { unsigned char : 2; unsigned char f : 1; char pad[3]; } Rec4D;
typedef struct { s8 pad[0x10]; s32 x10; s8 pad14[0x6C]; s8 x80[0x10]; } Rec90;
typedef struct { Vec m[4]; } Rec40;
typedef struct { s32 a; s32 b; } Word2B;
typedef struct { Qword a; Qword b; } Rec20E;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } Word4B;
typedef struct { s16 x, y, z; } Rec6;
typedef struct { unsigned char : 1; unsigned char f : 1; } Rec1;
typedef struct { s32 v[0x70]; } Word112;
typedef struct { s32 st; s32 pad[3]; } Word4C;
typedef struct { s32 id; s32 off; } Word2C;
typedef struct { s32 id; s32 o1; s32 o2; } Word3B;
typedef struct { u64 tbp:14; u64 tbw:6; u64 psm:6; u64 tw:4; u64 th:4; u64 rest:30; } Rec8B;
typedef struct { s32 a[4]; s32 arr[8]; } Word12B;
typedef struct { s32 x0; } Word1;


/* Plain records the units spelled alike, named by their shape (rename when the use is clear). */
typedef struct { u8 pad[0x140]; } Byte320;
typedef struct { f32 a[4]; f32 b[4]; } Float8;
typedef struct { u8 stat, second, minute, hour, pad, day, month, year; } Rec8a;
typedef struct { u8 b[4]; } Byte4;
typedef struct { u8 pad[8]; u16 x8; } Reca;
typedef struct { u8 a, b, c, d; } Rec4a;
typedef struct { f32 x, y, z; s32 w; } Word1a;
typedef struct { u8 pad[0x30]; f32 v[4]; } Rec40a;
typedef struct { f32 m[4][4]; } Float16;
typedef struct { u8 p:1; u8 v:1; } Rec1a;
typedef struct { u8 pad[0x22]; s16 x22; } Rec24;
typedef struct { u8 pad[0x16]; u16 x16; } Rec18;
typedef struct { u8 pad[0x10]; s32 x10; } Rec14;
typedef struct { s32 a; s32 b; s32 c8; s32 c; } Word4a;
typedef struct { Vec p; u8 pad[0x14]; s32 hit; u8 pad2[0x18]; } Rec40b;
typedef struct { u8 pad[2]; u8 x2; } Byte3;
typedef struct { f32 a; f32 b; } Float2;
typedef struct { u8 pad[0xE]; u16 xE; } Rec10a;
typedef struct { f32 v[8]; } Float8a;
typedef struct { u8 b0:1; u8 b1:1; u8 r:6; } Rec1b;
typedef union { u128 q[4]; f32 f[16]; } Rec40c;
typedef struct { u8 b0:1; } Rec1c;
typedef struct { u8 b[0x40]; } Byte64;
typedef struct { Vec a; f32 x10; f32 x14; f32 x18; u8 b1C; u8 b1D; u8 b1E; u8 b1F; u16 h20; u8 b22; u8 used; u8 pad[0xC]; } Rec30;
typedef struct { s8 pad[0xA]; u16 xA; s8 pad2[0x90 - 0xC]; } Rec90a;
typedef struct { u8 x0; u8 x1; u8 x2; u8 x3; u8 x4; u8 x5; } Byte6;
typedef struct { Mtx m; Float4 v40, v50, v60, v70; u8 pad80[0x1C]; s16 idx; u8 pad9E[0xB]; u8 fA9; u8 padAA[0x26]; } Recd0;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0x60 - 0x14]; Vec a, b, c; } Rec90b;
typedef struct { u8 pad[0x1D8]; u8 f; } Byte473;
typedef struct { u8 pad[0x1A]; u16 v; u8 pad2[0x14]; } Rec30a;
typedef struct { u8 pad[0x18]; u16 x18; u8 pad1A[0x16]; } Rec30b;
typedef struct { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; } Rec1d;
typedef struct { u8 b0:1; u8 b1:1; u8 b2:1; } Rec1e;
typedef struct { u8 pad[4]; u16 x4; u8 pad6[0x3A]; } Rec40d;
typedef struct { char p[0x1A]; u16 id; char rest[0x14]; } Rec30c;
typedef struct { u8 pad[0x50]; u32 a:11; u32 f:8; u32 b:13; u8 pad2[0x2C]; } Rec80;
typedef struct { u8 p:2; u8 v:1; } Rec1f;
typedef struct { Flags8 f; u8 pad[3]; } Rec4b;
typedef struct { f32 x, y, z; } Recc;
typedef struct { u8 hp; u8 rem; u8 c; u8 pad1; } Byte4a;
typedef struct { u16 v[8]; } Half8;
typedef struct { u8 pad[8]; u8 x8; } Byte9;
typedef struct { s32 *p; s32 n; f32 f; void *fn; s32 a; s32 b; void *cb; } Rec1ca;
typedef union { u32 w; struct { u8 r, g, b, a; } c; } Word1b;
typedef struct { u8 pad[0x30]; s32 x30; } Rec34;
typedef struct { u8 pad[0x30]; u32 x30[8]; s32 x50[8]; } Rec70;
typedef struct { u32 tag; u32 x4; u32 x8; u32 xC; u32 x10; u32 x14; u32 x18; u32 x1C; } Word8;
typedef struct { f32 x, z; } Rec8b;
typedef struct { s32 type; union { s32 i; f32 f; } v; } Rec8c;
typedef struct { s32 x0; s32 x4; s32 x8; u16 xC; u16 xE; } Rec10b;
typedef struct { s32 a; s32 b; char p8[0x10]; s32 x18; char p1c; u8 b1d; s16 h1e; char p20[0x30]; } Rec50;
typedef struct { s32 id; s32 h; f32 r; f32 pad0C; f32 f10; f32 f14; f32 f18; s8 s1C; f32 pos[4]; f32 v[4]; } Rec40e;
typedef struct { s8 on; s8 idx; s8 x2; s8 x3; s16 x4; s16 x6; s16 x8; s16 xA; s16 xC; s8 xE; s8 xF; u8 p10[0x40]; Vec v; u8 p60[0x20]; } Rec80a;
typedef struct { s32 idx; u8 pad4[0x3C]; } Rec40f;
typedef struct { s32 idx; u8 pad[0x3C]; } Rec40g;
typedef struct { s32 x0; s32 x4; u8 x8; u8 pad9[5]; u8 xE; } Rec10c;
typedef struct { u8 pad0[0x10]; u8 x10[0x18]; s32 x28; u8 x2C; u8 x2D; u8 x2E; u8 x2F; f32 x30; f32 x34; f32 x38; f32 x3C; } Rec40h;
typedef struct { u8 pad0[4]; s32 x4; u8 pad8[8]; u8 x10[0x10]; u8 x20[0x10]; } Rec30d;
typedef struct { u8 x0; } Byte1;
typedef struct { u8 pad[0x14]; f32 x14; f32 x18; u8 pad1C[0x10]; f32 x2C; f32 x30; u8 pad34[8]; u32 x3C; } Rec40i;
typedef union { u32 w; s8 b[4]; } Rec4c;
typedef union { s32 w; u8 b[4]; } Rec4d;
typedef struct { u64 a, b; f32 x, y; } Rec18a;
typedef struct { u32 idx; s32 f4; u8 pad8[0x24]; f32 x; f32 y; u8 pad34[0xC]; } Rec40j;
typedef struct { s16 x0, x2, x4, x6; u16 x8; u8 xA, xB; u8 padC[2]; u8 xE, xF; } Rec10d;
typedef struct { u8 pad0[0xC]; s32 xC; s32 arr[8]; } Rec30e;
typedef struct { s32 x0; s32 x4; u8 x8; u8 pad9; u8 xA; u8 padB[3]; u8 xE; } Rec10e;
typedef struct { s32 x0; u32 flags; u8 b8; char p9; u8 bA; char pB[3]; u8 bE; } Rec10f;
typedef struct { s32 x0; u32 flags; char p8[2]; u8 bA; char pB[3]; u8 bE; } Rec10g;
typedef struct { s32 x0; s32 x4; u8 x8; } Recca;
typedef struct { f32 m[4]; f32 x; f32 y; } Float6;
typedef struct { s32 x0; s32 x4; u8 pad8[8]; f32 v10[4]; f32 v20[4]; } Rec30f;
typedef struct { s32 x0; s32 x4; u8 x8; u8 pad9; u8 xA; u8 xB; u8 padC[2]; u8 xE; } Rec10h;
typedef struct { s32 x0; s32 x4; u8 x8; u8 x9; u8 xA; u8 xB; u8 xC; u8 xD; u8 xE; } Rec10i;
typedef struct { s32 x0; s32 x4; u8 x8; u8 x9; u8 xA; u8 xB; } Reccb;
typedef struct { s32 n; u8 *p; } Word1c;
typedef struct { u8 a:3; u8 b:5; } Rec1g;
typedef struct { u8 b[256]; } Byte256;
typedef union { u128 q[2]; s32 w[8]; f32 f[8]; void *p[8]; } Rec20a;
typedef struct { u8 pad0[4]; s32 x4; u8 pad8[2]; u8 xA; u8 padB[3]; u8 xE; } Rec10j;
typedef struct { u8 pad[5]; u8 kind; } Byte6a;
typedef struct { u8 a:3; u8 c:1; u8 d:1; u8 e:3; } Rec1h;
typedef struct { u8 pad0[0x10]; u8 x10[0x18]; s32 x28; u8 x2C[4]; f32 x30; f32 x34; f32 x38; f32 x3C; } Rec40k;
typedef struct { s32 idx; u8 pad4[0x28]; f32 f2C; f32 f30; u8 pad34[0xC]; } Rec40l;
typedef struct { u8 pad[0x6C]; s8 *p; } Byte108;

#endif
