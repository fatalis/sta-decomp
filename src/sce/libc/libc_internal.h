/*
 * sce/libc/libc_internal.h  (derived name: the file name is ours)
 *
 * newlib's declarations that are not in its public headers (its own
 * stdio/local.h, stdlib/mprec.h and malloc internals): the stream
 * primitives the stdio members share, the big-integer helpers dtoa and
 * strtod share with mprec, and the malloc arena state.  Each declaration is
 * the definition's in sce/libc where that is C, else the spelling its callers
 * carry.  The record types are left incomplete here: each member still types
 * the ones it reaches.
 */
#ifndef SCE_LIBC_LIBC_INTERNAL_H
#define SCE_LIBC_LIBC_INTERNAL_H

#include <reent.h>

extern int __malloc_sema;
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];
extern const double __mprec_tinytens[];

typedef struct _Bigint _Bigint;

struct __suio;

typedef unsigned int INTERNAL_SIZE_T;

struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};

typedef struct malloc_chunk *mchunkptr;

/* newlib's mallinfo record; mallocr keeps the arena total in it */
struct mallinfo {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
};

int __sread(void *cookie, char *buf, int n); /* definition in sce/ */
int __swrite(void *cookie, const char *buf, int n); /* definition in sce/ */
long __sseek(void *cookie, long offset, int whence); /* definition in sce/ */
int __sclose(void *cookie); /* definition in sce/ */
void __sinit(struct _reent *s); /* definition in sce/ */
void __smakebuf(FILE *fp); /* definition in sce/ */
int __srefill(FILE *fp); /* definition in sce/ */
int __swsetup(FILE *fp); /* definition in sce/ */
int __sfvwrite(FILE *fp, struct __suio *uio); /* definition in sce/ */
int __submore(FILE *fp); /* definition in sce/ */
char *__sccl(char *tab, char *fmt); /* definition in sce/ */
int __svfscanf(FILE *fp, const char *fmt0, char *ap); /* definition in sce/ */
int _fwalk(struct _reent *ptr, int (*function)()); /* definition in sce/ */
void _cleanup_r(struct _reent *ptr); /* definition in sce/ */
void std(FILE *fp, int flags, int file, struct _reent *data); /* definition in sce/ */
int _vfiprintf_r(void *data, FILE *fp, const char *fmt0, char *ap); /* definition in sce/ */
int _vfprintf_r(struct _reent *data, FILE *fp, const char *fmt0, char *ap); /* definition in sce/ */
_Bigint *_Balloc(struct _reent *ptr, int k); /* definition in sce/ */
void _Bfree(struct _reent *ptr, _Bigint *v); /* definition in sce/ */
_Bigint *_multadd(struct _reent *ptr, _Bigint *b, int m, int a); /* definition in sce/ */
_Bigint *_s2b(struct _reent *ptr, const char *s, int nd0, int nd,
        unsigned int y9); /* definition in sce/ */
int _hi0bits(unsigned int x); /* definition in sce/ */
int _lo0bits(unsigned int *y); /* definition in sce/ */
_Bigint *_i2b(struct _reent *ptr, int i); /* definition in sce/ */
_Bigint *_multiply(struct _reent *ptr, _Bigint *a, _Bigint *b); /* definition in sce/ */
_Bigint *_pow5mult(struct _reent *ptr, _Bigint *b, int k); /* definition in sce/ */
_Bigint *_lshift(struct _reent *ptr, _Bigint *b, int k); /* definition in sce/ */
int __mcmp(_Bigint *a, _Bigint *b); /* definition in sce/ */
_Bigint *__mdiff(struct _reent *ptr, _Bigint *a, _Bigint *b); /* definition in sce/ */
double _ulp(double x); /* definition in sce/ */
double _b2d(_Bigint *a, int *e); /* definition in sce/ */
_Bigint *_d2b(struct _reent *ptr, double d, int *e, int *bits); /* definition in sce/ */
double _ratio(_Bigint *a, _Bigint *b); /* definition in sce/ */
char *_dtoa_r(struct _reent *ptr, double _d, int mode, int ndigits, int *decpt, int *sign,
        char **rve); /* definition in sce/ */

/* newlib math.h's HUGE_VAL, the +infinity double s_infconst.c defines; the
   game's math.h (sce/libm) does not carry it */
union __dmath {
    unsigned int i[2];
    double d;
};

extern const union __dmath __infinity[]; /* definition in sce/ */

#define HUGE_VAL (__infinity[0].d)

extern struct malloc_chunk *__malloc_av_[]; /* definition in sce/ (stdlib/mallocr.c) */
extern unsigned long __malloc_trim_threshold; /* definition in sce/ (stdlib/mallocr.c) */
extern unsigned long __malloc_top_pad; /* definition in sce/ (stdlib/mallocr.c) */
extern char *__malloc_sbrk_base; /* definition in sce/ (stdlib/mallocr.c) */
extern struct mallinfo __malloc_current_mallinfo; /* definition in sce/ (stdlib/mallocr.c) */

void __malloc_lock(struct _reent *ptr); /* definition in sce/ */
void __malloc_unlock(struct _reent *ptr); /* definition in sce/ */
int _malloc_trim_r(struct _reent *reent_ptr, unsigned int pad); /* definition in sce/ */
#endif /* SCE_LIBC_LIBC_INTERNAL_H */
