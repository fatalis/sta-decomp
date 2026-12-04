/* Base integer and float types. */
#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

/* 1 when compiling for the PS2's EE (CodeWarrior, or ee-gcc for src/game/ee), 0 for any other
   target. Code tests it as a constant, not with #if, so both sides compile everywhere. */
#if defined(__MWERKS__) || defined(__R5900)
#define PLATFORM_PS2 1
#else
#define PLATFORM_PS2 0
#endif

/* An integer that holds a pointer: 32 bits on the EE, pointer-sized elsewhere. */
#if PLATFORM_PS2
typedef s32 sptr;
typedef u32 uptr;
#else
typedef __INTPTR_TYPE__ sptr;
typedef __UINTPTR_TYPE__ uptr;
#endif

#ifdef __MWERKS__
typedef __int128 s128;
typedef unsigned __int128 u128;
#else
typedef int s128 __attribute__((mode(TI)));
typedef unsigned int u128 __attribute__((mode(TI)));
#endif

#ifndef NULL
#define NULL 0
#endif

#endif
