/*
 * sce/libgcc/libgcc2.h
 *
 * The declarations this archive's members share, under the public name the
 * archive's own sources use for this header.  Nothing here is copied from an
 * SDK header.
 */
#ifndef SCE_LIBGCC_LIBGCC2_H
#define SCE_LIBGCC_LIBGCC2_H

typedef int SItype;
typedef unsigned int USItype;
typedef long long DItype;
typedef unsigned long long UDItype;
typedef float SFtype;
typedef double DFtype;

struct DIstruct {
    SItype low, high;
};

typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

#define SI_TYPE_SIZE 32
#define __BITS4 (SI_TYPE_SIZE / 4)
#define __ll_B ((USItype)1 << (SI_TYPE_SIZE / 2))
#define __ll_lowpart(t) ((USItype)(t) % __ll_B)
#define __ll_highpart(t) ((USItype)(t) / __ll_B)
#define WORD_SIZE (sizeof(SItype) * 8)
#define HIGH_WORD_COEFF (((UDItype)1) << WORD_SIZE)

typedef void (*func_ptr)(void);

/* _ctors.o's constructor and destructor lists, which __main.o walks. */
extern func_ptr __CTOR_LIST__[];
extern func_ptr __DTOR_LIST__[];

long long __fixunsdfdi(double a); /* definition in sce/libgcc/_fixunsdfdi.c */
/* The software floating point members' shared helpers: dp-bit.o's
   double-precision unpacker and __make_dp, which fp-bit.o's conversions call,
   and fp-bit.o's __make_fp, which dp-bit.o's conversions call. */
void __unpack_d(void *in, void *out); /* definition in sce/libgcc/dp-bit.c */
int __make_dp(int class, int sign, int exp, long long frac); /* definition in sce/libgcc/dp-bit.c */
void __make_fp(int class, int sign, int exp, int frac); /* definition in sce/libgcc/fp-bit.c */
#endif /* SCE_LIBGCC_LIBGCC2_H */
