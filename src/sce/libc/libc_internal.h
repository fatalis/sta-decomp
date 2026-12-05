#ifndef SCE_LIBC_LIBC_INTERNAL_H
#define SCE_LIBC_LIBC_INTERNAL_H

#include <reent.h>

/* newlib's integer the size of a pointer: 32 bits on the EE */
#ifdef __R5900
#define POINTER_INT int
#define POINTER_UINT unsigned int
#else
#define POINTER_INT __INTPTR_TYPE__
#define POINTER_UINT __UINTPTR_TYPE__
#endif

#define HUGE_VAL (__infinity[0].d)

typedef struct _Bigint _Bigint;

struct __siov {
    const void *iov_base;
    int iov_len;
};

struct __suio {
    struct __siov *uio_iov;
    int uio_iovcnt;
    int uio_resid;
};

union double_union {
    double d;
    unsigned int i[2];
};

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

union __dmath {
    unsigned int i[2];
    double d;
};

extern const union __dmath __infinity[];
extern struct malloc_chunk *__malloc_av_[];
extern struct mallinfo __malloc_current_mallinfo;
extern char *__malloc_sbrk_base;
extern int __malloc_sema;
extern unsigned long __malloc_top_pad;
extern unsigned long __malloc_trim_threshold;
extern const double __mprec_bigtens[];
extern const double __mprec_tens[];
extern const double __mprec_tinytens[];

_Bigint *_Balloc(struct _reent *ptr, int k);
void _Bfree(struct _reent *ptr, _Bigint *v);
void __malloc_lock(struct _reent *ptr);
void __malloc_unlock(struct _reent *ptr);
int __mcmp(_Bigint *a, _Bigint *b);
_Bigint *__mdiff(struct _reent *ptr, _Bigint *a, _Bigint *b);
char *__sccl(char *tab, char *fmt);
int __sclose(void *cookie);
int __sfvwrite(FILE *fp, struct __suio *uio);
void __sinit(struct _reent *s);
void __smakebuf(FILE *fp);
int __sread(void *cookie, char *buf, int n);
int __srefill(FILE *fp);
long __sseek(void *cookie, long offset, int whence);
int __submore(FILE *fp);
int __svfscanf(FILE *fp, const char *fmt0, char *ap);
int __swrite(void *cookie, const char *buf, int n);
int __swsetup(FILE *fp);
double _b2d(_Bigint *a, int *e);
void _cleanup_r(struct _reent *ptr);
_Bigint *_d2b(struct _reent *ptr, double d, int *e, int *bits);
char *_dtoa_r(
        struct _reent *ptr, double _d, int mode, int ndigits, int *decpt, int *sign, char **rve);
int _fwalk(struct _reent *ptr, int (*function)());
int _hi0bits(unsigned int x);
_Bigint *_i2b(struct _reent *ptr, int i);
int _lo0bits(unsigned int *y);
_Bigint *_lshift(struct _reent *ptr, _Bigint *b, int k);
int _malloc_trim_r(struct _reent *reent_ptr, unsigned int pad);
_Bigint *_multadd(struct _reent *ptr, _Bigint *b, int m, int a);
_Bigint *_multiply(struct _reent *ptr, _Bigint *a, _Bigint *b);
_Bigint *_pow5mult(struct _reent *ptr, _Bigint *b, int k);
double _ratio(_Bigint *a, _Bigint *b);
_Bigint *_s2b(struct _reent *ptr, const char *s, int nd0, int nd, unsigned int y9);
double _ulp(double x);
int _vfiprintf_r(void *data, FILE *fp, const char *fmt0, char *ap);
int _vfprintf_r(struct _reent *data, FILE *fp, const char *fmt0, ee_va_list ap);
void std(FILE *fp, int flags, int file, struct _reent *data);
#endif /* SCE_LIBC_LIBC_INTERNAL_H */
