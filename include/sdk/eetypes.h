#ifndef EETYPES_H
#define EETYPES_H

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;

#if defined(__MWERKS__) || defined(__R5900)
typedef unsigned long u_long;
#else
/* The EE's long is 64 bits; a modern compiler's 32-bit MIPS target has a 32-bit long. */
typedef unsigned long long u_long;
#endif

typedef int long128 __attribute__((mode(TI)));
typedef unsigned int u_long128 __attribute__((mode(TI)));
#endif
