/* libm.a member s_copysign.o (KFIV: not in ICO) */
#include <math_private.h>
#include <math.h>

/* Double sign transfer on the high word, the fdlibm idiom (netlib's fdlibm,
   math_private.h): the member's own word access, no other member's helper. */

double copysign(double x, double y) {
    unsigned int hx, hy;

    GET_HIGH_WORD(hx, x);
    GET_HIGH_WORD(hy, y);
    SET_HIGH_WORD(x, (hx & 0x7fffffff) | (hy & 0x80000000));
    return x;
}
