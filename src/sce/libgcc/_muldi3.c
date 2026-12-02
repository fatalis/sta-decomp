#include "libgcc2.h"

#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 4)
/* modern compilers have no "h" (HI register) constraint: the C form newer longlong.h uses */
#define umul_ppmm(w1, w0, u, v)                                                   \
    do {                                                                          \
        unsigned long long __x = (unsigned long long)(USItype)(u) * (USItype)(v); \
        (w1) = (USItype)(__x >> 32);                                              \
        (w0) = (USItype)__x;                                                      \
    } while (0)
#else
#define umul_ppmm(w1, w0, u, v)                        \
    __asm__("multu %2,%3"                              \
            : "=l"((USItype)(w0)), "=h"((USItype)(w1)) \
            : "d"((USItype)(u)), "d"((USItype)(v)))
#endif
#define __umulsidi3(u, v)                       \
    ({                                          \
        DIunion __w;                            \
        umul_ppmm(__w.s.high, __w.s.low, u, v); \
        __w.ll;                                 \
    })

DItype __muldi3(DItype u, DItype v) {
    DIunion w;
    DIunion uu, vv;

    uu.ll = u;
    vv.ll = v;
    w.ll = __umulsidi3(uu.s.low, vv.s.low);
    w.s.high += ((USItype)uu.s.low * (USItype)vv.s.high + (USItype)uu.s.high * (USItype)vv.s.low);

    return w.ll;
}
