/* libm.a member w_pow.o (STA: this game's libm is built with _IEEE_LIBM: the
 * wrapper only calls the kernel) */
#include <math.h>
#include <math_private.h>

double pow(double x, double y) {
    return __ieee754_pow(x, y);
}
