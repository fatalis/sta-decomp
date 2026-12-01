/* libm.a member wf_pow.o (STA: this game's libm is built with _IEEE_LIBM: the
 * wrapper only calls the kernel) */
#include <math.h>
#include <math_private.h>

float powf(float x, float y) {
    return __ieee754_powf(x, y);
}
